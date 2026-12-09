local effects = require("viblivion.effects")
local particles = require("viblivion.scene-particles")
local settings = require("viblivion.settings")
local page = require("viblivion.mod-page")
local vec = vector.create
local slot = "weather.snow"
local fire = "textures/magic/fireareaeffect/areaeffect09.dds"
local modes = {"fallback", "replace", "append"}
local state = {}
assert(settings.add("composition", {label = "Snow interaction", minimum = 0, maximum = 2, step = 1, initial = 1}))
assert(settings.bind("composition", state))
assert(page.segments("composition", {"Yield", "Override", "Same Time"}))
assert(page.status("other", "Checking snow replacements"))

local rocks, bursts = {}, {}
local credit = 0
local previous, worldId
local function between(a, b) return a + (b-a)*math.random() end
local function impact(hit)
    local sparks = {}
    for i = 1, 12 do
        sparks[i] = vec(between(-150, 150), between(-150, 150), between(40, 215))
    end
    table.insert(bursts, {position = hit, age = 0, sparks = sparks})
end

local function meteorShower(frame)
    local dt = math.clamp(frame.dt, 0, 0.25)
    if frame.restarted or frame.worldId ~= worldId or (previous and vector.magnitude(frame.anchor-previous) > 1500) then
        table.clear(rocks)
        table.clear(bursts)
        credit = 1
        previous = nil
    end
    local motion = vec(0, 0, 0)
    if previous and dt > 0 then
        local travel = frame.anchor - previous
        motion = vec(travel.x, travel.y, 0) * math.min(0.8/dt, 700/math.max(vector.magnitude(travel), 1))
    end
    previous, worldId = frame.anchor, frame.worldId
    credit += dt * 5 * frame.intensity
    while credit >= 1 do
        credit -= 1
        table.insert(rocks, {
            position = frame.anchor + motion + vec(between(-570, 570), between(-570, 570), between(470, 720)),
            velocity = vec(between(-145, 145), between(-145, 145), between(-630, -420)), age = 0,
        })
    end
    for i = #rocks, 1, -1 do
        local rock = rocks[i]
        local dest = rock.position + rock.velocity*dt
        local hit = if dt > 0 then particles.cast(rock.position, dest) else nil
        if hit then
            impact(hit)
            table.remove(rocks, i)
        elseif rock.age > 4 then
            table.remove(rocks, i)
        else
            rock.position = dest
            rock.velocity += vec(0, 0, -120)*dt
            rock.age += dt
            for j = 4, 0, -1 do
                particles.sprite(fire, dest-rock.velocity*(0.024*j), 15-j*2, if j == 0 then 0xffe4a0 else 0xff742f,
                    (1-j*0.13)*frame.intensity)
            end
        end
    end
    for i = #bursts, 1, -1 do
        local burst = bursts[i]
        local t = burst.age
        if t >= 0.65 then table.remove(bursts, i) continue end
        local fade = (1-t/0.65)*frame.intensity
        particles.sprite(fire, burst.position + vec(0, 0, 9), 22+80*t, 0xffb550, fade)
        for _, v in burst.sparks do
            particles.sprite(fire, burst.position + v*t - vec(0, 0, 160*t*t), 4+4*fade, 0xff711b, fade)
        end
        burst.age += dt
    end
end

local mode = state.composition
local previousProvider
assert(effects.register(slot, 50, modes[mode+1], meteorShower))
return {
    onFrame = function()
        local provider = effects.winner(slot, true) or "original game"
        if provider ~= previousProvider then
            page.update("other", "Underlying snow from " .. provider)
            previousProvider = provider
        end
        if state.composition ~= mode then
            mode = state.composition
            assert(effects.configure(slot, 50, modes[mode+1]))
        end
    end,
}
