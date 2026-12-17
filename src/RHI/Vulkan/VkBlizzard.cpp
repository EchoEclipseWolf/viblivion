// Persistent blowing snow. The game supplies weather and a small terrain
// snapshot. Only a timing query and eight counters return from the GPU.
#include "RHI/Vulkan/VkDevice.h"
#include "RHI/Blizzard.h"
#include <algorithm>

namespace rhi
{
namespace vk
{
#include "VkBlizzardShaders.inl"

static constexpr uint32_t kSnowMax = 200000;
struct SnowCounters
{
    VkDrawIndirectCommand draw;
    uint32_t held, visibleHeld, distant, depthHits;
};
static_assert(sizeof(SnowCounters) == 32, "Visible header");
struct SnowSlot
{
    GpuBuffer counters;
    uint64_t serial = 0;
    uint32_t simulated = 0, revision = 0;
    bool captured = false;
};
struct SnowPipe
{
    VkFormat color, depth;
    uint32_t samples;
    VkPipeline pipeline;
};
struct BlizzardState
{
    GpuBuffer particles, visible, flow, surface;
    VkDescriptorSetLayout set = VK_NULL_HANDLE;
    VkPipelineLayout layout = VK_NULL_HANDLE;
    VkPipeline wind = VK_NULL_HANDLE, step[2] = {};
    VkShaderModule vs = VK_NULL_HANDLE, fs = VK_NULL_HANDLE;
    VkSampler sampler = VK_NULL_HANDLE;
    std::vector<SnowPipe> graphics;
    VkQueryPool timer = VK_NULL_HANDLE;
    uint64_t timestampMask = 0;
    SnowSlot slots[kFrames];
    uint32_t tick = 0, generation = 0, initialized = 0, frames = 0;
    BlizzardBudget control;
    float reach = 0.f, height = 0.f;
};

static VkShaderModule SnowModule(VulkanDevice* d, SnowProgram program)
{
    std::vector<uint32_t> code;
    std::string log;
    auto source = SnowShader(program);
    if (!d->m_kCompiler.Compile(source.glsl, source.stage, source.name, code, log))
    {
        Log("Vulkan: Blizzard shader %s failed: %s", source.name, log.c_str());
        return VK_NULL_HANDLE;
    }
    VkShaderModuleCreateInfo ci = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};
    ci.codeSize = code.size() * sizeof(uint32_t);
    ci.pCode = code.data();
    VkShaderModule module = VK_NULL_HANDLE;
    if (vkCreateShaderModule(d->m_hDevice, &ci, nullptr, &module) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    return module;
}

static VkPipeline SnowCompute(VulkanDevice* d, BlizzardState& s, SnowProgram program)
{
    VkShaderModule module = SnowModule(d, program);
    if (!module)
        return VK_NULL_HANDLE;
    VkComputePipelineCreateInfo ci = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
    ci.stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO};
    ci.stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
    ci.stage.module = module;
    ci.stage.pName = "main";
    ci.layout = s.layout;
    VkPipeline pipe = VK_NULL_HANDLE;
    VkResult result = vkCreateComputePipelines(d->m_hDevice, d->m_hPipelineCache, 1, &ci, nullptr, &pipe);
    vkDestroyShaderModule(d->m_hDevice, module, nullptr);
    return result == VK_SUCCESS ? pipe : VK_NULL_HANDLE;
}

static bool SnowInit(VulkanDevice* d, BlizzardState& s)
{
    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(d->m_hPhysical, &count, nullptr);
    std::vector<VkQueueFamilyProperties> queues(count);
    vkGetPhysicalDeviceQueueFamilyProperties(d->m_hPhysical, &count, queues.data());
    const auto& q = queues[d->m_uiQueueFamily];
    if (!(q.queueFlags & VK_QUEUE_COMPUTE_BIT))
        return false;
    VkDevice device = d->m_hDevice;
    const VkShaderStageFlags cs = VK_SHADER_STAGE_COMPUTE_BIT;
    VkDescriptorSetLayoutBinding bindings[] = {
        {0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 1, cs, nullptr},
        {1, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, cs, nullptr},
        {2, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, cs | VK_SHADER_STAGE_VERTEX_BIT, nullptr},
        {3, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, cs, nullptr},
        {4, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, cs, nullptr},
        {5, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, cs, nullptr}};
    VkDescriptorSetLayoutCreateInfo set = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
    set.flags = VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR;
    set.bindingCount = 6;
    set.pBindings = bindings;
    if (vkCreateDescriptorSetLayout(device, &set, nullptr, &s.set) != VK_SUCCESS)
        return false;
    VkPipelineLayoutCreateInfo layout = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    layout.setLayoutCount = 1;
    layout.pSetLayouts = &s.set;
    if (vkCreatePipelineLayout(device, &layout, nullptr, &s.layout) != VK_SUCCESS)
        return false;
    VkSamplerCreateInfo sample = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    sample.magFilter = sample.minFilter = VK_FILTER_NEAREST;
    sample.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
    sample.addressModeU = sample.addressModeV = sample.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (vkCreateSampler(device, &sample, nullptr, &s.sampler) != VK_SUCCESS)
        return false;
    s.wind = SnowCompute(d, s, SnowProgram::Wind);
    s.vs = SnowModule(d, SnowProgram::Vertex);
    s.fs = SnowModule(d, SnowProgram::Fragment);
    if (!s.wind || !s.vs || !s.fs)
        return false;
    const VkBufferUsageFlags storage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;
    if (!d->CreateBuffer(kSnowMax * 80ULL, storage, false, s.particles) || // five vec4s per Flake
        !d->CreateBuffer(kSnowMax * 48ULL + sizeof(SnowCounters),
                         storage | VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT |
                             VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                         false, s.visible) ||
        !d->CreateBuffer(4ULL * 48 * 48 * 16 * 16, storage, false, s.flow) ||
        !d->CreateBuffer(4ULL * 24 * 24 * 24, storage, false, s.surface))
        return false;
    for (auto& slot : s.slots)
        if (!d->CreateBuffer(sizeof(SnowCounters), VK_BUFFER_USAGE_TRANSFER_DST_BIT, true, slot.counters))
            return false;
    if (q.timestampValidBits)
    {
        s.timestampMask = UINT64_MAX >> (64 - q.timestampValidBits);
        VkQueryPoolCreateInfo timer = {VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO};
        timer.queryCount = 2 * kFrames;
        timer.queryType = VK_QUERY_TYPE_TIMESTAMP;
        if (vkCreateQueryPool(device, &timer, nullptr, &s.timer) != VK_SUCCESS)
            s.timer = VK_NULL_HANDLE;
    }
    Log("Vulkan: Blizzard GPU ready, %u slots, %s", kSnowMax, s.timer ? "timed budget" : "fixed count");
    return true;
}

void VulkanDevice::BlizzardDestroy()
{
    if (!m_pBlizzard)
        return;
    auto& s = *m_pBlizzard;
    for (auto& p : s.graphics)
        vkDestroyPipeline(m_hDevice, p.pipeline, nullptr);
    for (auto p : s.step)
        if (p)
            vkDestroyPipeline(m_hDevice, p, nullptr);
    if (s.wind)
        vkDestroyPipeline(m_hDevice, s.wind, nullptr);
    if (s.vs)
        vkDestroyShaderModule(m_hDevice, s.vs, nullptr);
    if (s.fs)
        vkDestroyShaderModule(m_hDevice, s.fs, nullptr);
    if (s.sampler)
        vkDestroySampler(m_hDevice, s.sampler, nullptr);
    if (s.layout)
        vkDestroyPipelineLayout(m_hDevice, s.layout, nullptr);
    if (s.set)
        vkDestroyDescriptorSetLayout(m_hDevice, s.set, nullptr);
    if (s.timer)
        vkDestroyQueryPool(m_hDevice, s.timer, nullptr);
    for (auto& slot : s.slots)
        DestroyBuffer(slot.counters);
    DestroyBuffer(s.particles);
    DestroyBuffer(s.visible);
    DestroyBuffer(s.flow);
    DestroyBuffer(s.surface);
    delete m_pBlizzard;
    m_pBlizzard = nullptr;
}

static VkPipeline SnowGraphics(VulkanDevice* d, BlizzardState& s, const GpuImage& color, const GpuImage& depth)
{
    for (const auto& p : s.graphics)
        if (p.color == color.format && p.depth == depth.format && p.samples == color.samples)
            return p.pipeline;
    VkPipelineShaderStageCreateInfo stages[2] = {};
    for (int i = 0; i < 2; ++i)
    {
        stages[i].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        stages[i].stage = i ? VK_SHADER_STAGE_FRAGMENT_BIT : VK_SHADER_STAGE_VERTEX_BIT;
        stages[i].module = i ? s.fs : s.vs;
        stages[i].pName = "main";
    }
    VkPipelineVertexInputStateCreateInfo vi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo ia = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO};
    ia.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
    VkPipelineViewportStateCreateInfo vp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO};
    vp.viewportCount = vp.scissorCount = 1;
    VkPipelineRasterizationStateCreateInfo rs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO};
    rs.polygonMode = VK_POLYGON_MODE_FILL;
    rs.cullMode = VK_CULL_MODE_NONE;
    rs.lineWidth = 1.f;
    VkPipelineMultisampleStateCreateInfo ms = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO};
    ms.rasterizationSamples = (VkSampleCountFlagBits)color.samples;
    VkPipelineDepthStencilStateCreateInfo ds = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO};
    ds.depthTestEnable = VK_TRUE;
    ds.depthCompareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    ds.depthWriteEnable = VK_FALSE;
    VkPipelineColorBlendAttachmentState blend = {};
    blend.blendEnable = VK_TRUE;
    blend.srcColorBlendFactor = VK_BLEND_FACTOR_SRC_ALPHA;
    blend.dstColorBlendFactor = VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA;
    blend.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    blend.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    blend.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT;
    VkPipelineColorBlendStateCreateInfo cb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO};
    cb.attachmentCount = 1;
    cb.pAttachments = &blend;
    VkDynamicState dyn[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR};
    VkPipelineDynamicStateCreateInfo dynamic = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO};
    dynamic.dynamicStateCount = 2;
    dynamic.pDynamicStates = dyn;
    VkPipelineRenderingCreateInfo rendering = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    rendering.colorAttachmentCount = 1;
    rendering.pColorAttachmentFormats = &color.format;
    rendering.depthAttachmentFormat = depth.format;
    if (depth.aspect & VK_IMAGE_ASPECT_STENCIL_BIT)
        rendering.stencilAttachmentFormat = depth.format;
    VkGraphicsPipelineCreateInfo info = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO};
    info.pNext = &rendering;
    info.stageCount = 2;
    info.pStages = stages;
    info.pVertexInputState = &vi;
    info.pInputAssemblyState = &ia;
    info.pViewportState = &vp;
    info.pRasterizationState = &rs;
    info.pMultisampleState = &ms;
    info.pDepthStencilState = &ds;
    info.pColorBlendState = &cb;
    info.pDynamicState = &dynamic;
    info.layout = s.layout;
    VkPipeline pipe = VK_NULL_HANDLE;
    if (vkCreateGraphicsPipelines(d->m_hDevice, d->m_hPipelineCache, 1, &info, nullptr, &pipe) != VK_SUCCESS)
        return VK_NULL_HANDLE;
    s.graphics.push_back({color.format, depth.format, color.samples, pipe});
    return pipe;
}

// Look back at the completed frame slot. Never wait for a query, map a live
// particle buffer or read back a draw count in order to submit work.
static void SnowFeedback(VulkanDevice* d, BlizzardState& s, const BlizzardFrame& f)
{
    auto& slot = s.slots[d->m_uiFrame];
    auto& control = s.control;
    control.Configure(f.options.x, f.options.z, s.generation != f.options.w);
    if (!slot.serial || slot.serial > d->m_uiCompleted)
        return;
    if (s.timer)
    {
        uint64_t times[2];
        if (vkGetQueryPoolResults(d->m_hDevice, s.timer, d->m_uiFrame * 2, 2, sizeof(times), times, sizeof(uint64_t),
                                  VK_QUERY_RESULT_64_BIT) == VK_SUCCESS)
        {
            float ms = float((times[1] - times[0]) & s.timestampMask) * d->m_kProps.limits.timestampPeriod * .000001f;
            control.Sample(ms, slot.revision);
        }
    }
    if (slot.captured && slot.revision == control.revision)
    {
        SnowCounters counts;
        vmaInvalidateAllocation(d->m_hAllocator, slot.counters.alloc, 0, sizeof(counts));
        memcpy(&counts, slot.counters.mapped, sizeof(counts));
        Log("Blizzard GPU: simulated=%u/%u drawn=%u distant=%u wall=%u inView=%u depthHits=%u "
            "avg=%.3fms budget=%ums range=%.0f/%.0f/%.0f height=%.0f quality=%u paths=%.0f",
            slot.simulated, control.requested, counts.draw.instanceCount, counts.distant, counts.held,
            counts.visibleHeld, counts.depthHits, control.average, control.budget, f.radius.x, f.radius.y, f.radius.z,
            f.radius.w, f.options.y, f.amount.y);
    }
    slot.serial = 0;
}

static void SnowBarrier(VkCommandBuffer cmd, VkPipelineStageFlags2 from, VkAccessFlags2 writes,
                        VkPipelineStageFlags2 to, VkAccessFlags2 access)
{
    VkMemoryBarrier2 b = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2};
    b.srcStageMask = from;
    b.srcAccessMask = writes;
    b.dstStageMask = to;
    b.dstAccessMask = access;
    VkDependencyInfo dep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    dep.memoryBarrierCount = 1;
    dep.pMemoryBarriers = &b;
    vkCmdPipelineBarrier2(cmd, &dep);
}

// Use a compute-specific dependency for the brief read-only depth interval.
// All ordinary engine depth transitions retain their existing stage masks.
static void SnowDepth(VkCommandBuffer cmd, GpuImage& z, bool read)
{
    const auto tests = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    VkImageMemoryBarrier2 b = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2};
    b.srcStageMask = read ? tests : VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    b.srcAccessMask = read ? VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT : VK_ACCESS_2_SHADER_READ_BIT;
    b.dstStageMask = read ? VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT : tests;
    b.dstAccessMask =
        read ? VK_ACCESS_2_SHADER_READ_BIT
             : VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    b.oldLayout = z.layout;
    b.newLayout =
        read ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.image = z.image;
    b.subresourceRange = {z.aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS};
    VkDependencyInfo dep = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    dep.imageMemoryBarrierCount = 1;
    dep.pImageMemoryBarriers = &b;
    vkCmdPipelineBarrier2(cmd, &dep);
    z.layout = b.newLayout;
}

void VulkanDevice::DrawBlizzard(const BlizzardFrame& f)
{
    EmitData(&f, sizeof(f), [this](const void* p) { W_DrawBlizzard(*static_cast<const BlizzardFrame*>(p)); });
}

void VulkanDevice::W_DrawBlizzard(const BlizzardFrame& f)
{
    if (!SupportsBlizzard() || !m_apRT[0] || !m_pDS || !m_apRT[0]->m_pStorage->hasImage ||
        !m_pDS->m_pStorage->hasImage || m_apRT[1] || m_apRT[2] || m_apRT[3] || !m_kViewport.Width ||
        !m_kViewport.Height || !f.options.x || f.options.x > kSnowMax || f.options.y < 1 || f.options.y > 4 ||
        f.step.w < 1 || f.step.w > 4)
        return;
    auto& color = m_apRT[0]->m_pStorage->img;
    auto& depth = m_pDS->m_pStorage->img;
    if (color.samples != depth.samples || depth.layout == VK_IMAGE_LAYOUT_UNDEFINED)
        return;
    auto fail = [this](const char* stage) {
        Log("Vulkan: Blizzard %s unavailable, using Classic", stage);
        m_bBlizzardFailed.store(true, std::memory_order_relaxed);
    };
    if (!m_pBlizzard)
    {
        m_pBlizzard = new BlizzardState;
        if (!SnowInit(this, *m_pBlizzard))
        {
            fail("initialization");
            return;
        }
    }
    BlizzardState& s = *m_pBlizzard;
    bool read = depth.samples == 1 && depth.sampledView != VK_NULL_HANDLE;
    if (!s.step[read])
    {
        s.step[read] = SnowCompute(this, s, read ? SnowProgram::Depth : SnowProgram::Step);
        if (!s.step[read])
        {
            fail("particle pipeline");
            return;
        }
        Log("Vulkan: Blizzard target %ux%u, samples=%u, depth contacts=%d, color=%d, depth=%d", color.width,
            color.height, color.samples, int(read), int(color.format), int(depth.format));
    }
    VkPipeline graphics = SnowGraphics(this, s, color, depth);
    if (!graphics)
    {
        fail("graphics pipeline");
        return;
    }
    SnowFeedback(this, s, f);
    auto& slot = s.slots[m_uiFrame];
    if (slot.serial)
        return; // already rendered the main world in this command buffer
    VkBuffer buffer;
    VkDeviceSize offset;
    uint8_t* mapped;
    if (!RingAlloc(sizeof(f), m_kProps.limits.minUniformBufferOffsetAlignment, buffer, offset, mapped))
    {
        fail("frame upload");
        return;
    }
    float reach = (std::max)(f.radius.x, f.radius.y);
    bool reset = f.options.w != s.generation || reach != s.reach || f.radius.w != s.height;
    BlizzardFrame snapshot = f;
    snapshot.step.y = s.control.limit;
    snapshot.step.z = reset ? 0 : s.initialized;
    if (f.step.x == s.tick && !reset)
        snapshot.anchor.w = 0.f;
    snapshot.viewport = {float(m_kViewport.X) + .5f, float(m_kViewport.Y) + .5f, float(m_kViewport.Width),
                         float(m_kViewport.Height)};
    memcpy(mapped, &snapshot, sizeof(snapshot));
    s.initialized = s.control.limit;
    s.reach = reach;
    s.height = f.radius.w;
    s.tick = f.step.x;
    s.generation = f.options.w;

    EndRendering();
    VkCommandBuffer cmd = MainCmd();
    uint32_t query = m_uiFrame * 2;
    if (s.timer)
    {
        vkCmdResetQueryPool(cmd, s.timer, query, 2);
        vkCmdWriteTimestamp2(cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s.timer, query);
    }
    constexpr auto cs = VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    constexpr auto transfer = VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT;
    constexpr auto consumers = VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT | VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | transfer;
    constexpr auto tests = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    constexpr auto output = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
    SnowBarrier(cmd, cs | consumers, VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT, cs | transfer,
                VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT);
    SnowCounters clear = {{4, 0, 0, 0}, 0, 0, 0, 0};
    vkCmdUpdateBuffer(cmd, s.visible.buffer, 0, sizeof(clear), &clear);
    if (read)
    {
        Transition(cmd, depth, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL);
        SnowDepth(cmd, depth, true);
    }
    VkDescriptorBufferInfo buffers[] = {{buffer, offset, sizeof(snapshot)},
                                        {s.particles.buffer, 0, s.particles.size},
                                        {s.visible.buffer, 0, s.visible.size},
                                        {s.flow.buffer, 0, s.flow.size},
                                        {s.surface.buffer, 0, s.surface.size}};
    VkDescriptorImageInfo image = {s.sampler, depth.sampledView, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet writes[6] = {};
    for (uint32_t i = 0; i < 6; ++i)
    {
        auto& w = writes[i];
        w.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        w.dstBinding = i;
        w.descriptorCount = 1;
        w.descriptorType = !i       ? VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
                           : i == 5 ? VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER
                                    : VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
        if (i == 5)
            w.pImageInfo = &image;
        else
            w.pBufferInfo = &buffers[i];
    }
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, s.wind);
    vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, s.layout, 0, read ? 6 : 5, writes);
    uint32_t n = 16 + 8 * f.options.y;
    uint32_t h = 4 + 3 * f.options.y;
    uint32_t levels = f.radius.y <= 768.f ? 1 : f.radius.y <= 1536.f ? 2 : f.radius.y <= 3072.f ? 3 : 4;
    vkCmdDispatch(cmd, (n * n * h * levels + 127) / 128, 1, 1);
    SnowBarrier(cmd, cs | transfer, VK_ACCESS_2_SHADER_WRITE_BIT | VK_ACCESS_2_TRANSFER_WRITE_BIT, cs,
                VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_SHADER_WRITE_BIT);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, s.step[read]);
    vkCmdDispatch(cmd, (s.control.limit + 127) / 128, 1, 1);
    SnowBarrier(cmd, cs, VK_ACCESS_2_SHADER_WRITE_BIT, consumers,
                VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT | VK_ACCESS_2_SHADER_READ_BIT | VK_ACCESS_2_TRANSFER_READ_BIT);
    slot.captured = (s.frames % 120 == 0) || reset;
    if (slot.captured)
    {
        VkBufferCopy copy = {0, 0, sizeof(SnowCounters)};
        vkCmdCopyBuffer(cmd, s.visible.buffer, slot.counters.buffer, 1, &copy);
        SnowBarrier(cmd, transfer, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_HOST_BIT,
                    VK_ACCESS_2_HOST_READ_BIT);
    }
    if (read)
        SnowDepth(cmd, depth, false);
    SnowBarrier(cmd, output | tests,
                VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT, output | tests,
                VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT |
                    VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT);
    BeginRenderingIfNeeded();
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, graphics);
    vkCmdPushDescriptorSetKHR(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, s.layout, 0, 1, &writes[2]);
    const auto& v = snapshot.viewport;
    VkViewport viewport = {v.x, v.y + v.w, v.z, -v.w, 0.f, 1.f};
    VkRect2D scissor = {{0, 0}, {(std::min)(color.width, depth.width), (std::min)(color.height, depth.height)}};
    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &scissor);
    vkCmdDrawIndirect(cmd, s.visible.buffer, 0, 1, sizeof(VkDrawIndirectCommand));
    if (s.timer)
        vkCmdWriteTimestamp2(cmd, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, s.timer, query + 1);
    slot.serial = m_uiSerial;
    slot.simulated = s.control.limit;
    slot.revision = s.control.revision;
    ++s.frames;
    m_hBoundPipeline = VK_NULL_HANDLE;
    m_bDynValid = false;
    m_bPushValid = false;
    m_hBoundUboBuffer = VK_NULL_HANDLE;
    m_bKeyStateDirty = m_bDynDirty = true;
}
} // namespace vk
} // namespace rhi
