// Vulkan RHI backend: single-frame trace for debugging (VK_RHI_TRACE_FRAME=<present number>).
#include "RHI/Vulkan/VkDevice.h"

#include <stdarg.h>
#include <stdio.h>

namespace rhi
{
namespace vk
{

void VulkanDevice::Trace(const char* pFormat, ...)
{
    if (!m_bTracing || !m_pTrace)
        return;
    va_list k;
    va_start(k, pFormat);
    vfprintf(m_pTrace, pFormat, k);
    va_end(k);
    fputc('\n', m_pTrace);
}

std::string VulkanDevice::Describe(VkSurfaceObj* p)
{
    if (!p)
        return "null";
    char ac[160];
    sprintf(ac, "%p %ux%u fmt %u lvl %u face %u%s", (void*)p->m_pStorage, p->Width(), p->Height(),
            (unsigned)p->m_pStorage->d3dFormat, p->Level(), p->Face(), p->m_pContainer ? " (tex)" : "");
    return ac;
}

std::string VulkanDevice::Describe(BaseTexture* p)
{
    TexStorage* s = StorageOf(p);
    if (!s)
        return "null";
    char ac[160];
    sprintf(ac, "%p %s %ux%u fmt %u lv %u usage 0x%X%s", (void*)s,
            s->type == D3DRTYPE_CUBETEXTURE ? "cube" : s->type == D3DRTYPE_VOLUMETEXTURE ? "vol" : "2d", s->width,
            s->height, (unsigned)s->d3dFormat, s->levels, s->usage, s->hasImage ? "" : " NOIMAGE");
    return ac;
}

void VulkanDevice::TraceDumpRT(const char* pWhy)
{
    if (!m_bTracing || !m_apRT[0])
        return;
    char ac[64];
    sprintf(ac, "VkTrace_%03u.png", m_uiTraceDump++);
    HRESULT hr = SaveSurfaceToFile(ac, m_apRT[0]);
    Trace("  -> dump RT0 %s to %s (%s, %u draws, hr 0x%08X)", Describe(m_apRT[0]).c_str(), ac, pWhy,
          m_uiTraceDrawsInRT, (unsigned)hr);
    if (m_pDS)
    {
        sprintf(ac, "VkTrace_%03u_depth.png", m_uiTraceDump - 1);
        SaveSurfaceToFile(ac, m_pDS);
    }
    m_uiTraceDrawsInRT = 0;
}

}  // namespace vk
}  // namespace rhi
