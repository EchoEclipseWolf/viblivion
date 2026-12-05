local gameplay = require("viblivion.gameplay")

assert(gameplay.addScale("playerStrengthCapacity", {
    label = "Strength multiplier", suffix = "x",
    minimum = 1, maximum = 20, step = 1, initial = 10,
    factorAtMinimum = 1, factorAtMaximum = 20,
}))

return {}
