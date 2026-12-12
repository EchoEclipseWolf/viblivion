// Match the usable rectangle of the game's map, with north at the top.
export function project(npc, [west, north, east, south, width, height]) {
  return [(npc.x - west) / (east - west) * width, (north - npc.y) / (north - south) * height]
}

export const detailZoom = 6
export const maxZoom = 100

export function dotSize(zoom) {
  // Equal wheel steps multiply zoom, so interpolate in log space.
  const t = Math.log(Math.min(maxZoom, Math.max(detailZoom, zoom)) / detailZoom) /
    Math.log(maxZoom / detailZoom)
  const radius = 1 + 4*t
  return {radius, gap: 2*radius*0.2} // centers may be one fifth of a diameter apart
}

export function matches(npc, rule) {
  switch (rule.field) {
    case 'vendor': return Boolean(npc.services & 0x3d9f)
    case 'guard': return npc.guard
    case 'essential': return npc.essential
    case 'tier': return npc.tier === Number(rule.value)
    case 'level': return npc.level >= Number(rule.value)
    case 'service': return Boolean(npc.services & Number(rule.value))
    case 'name': case 'role': case 'place':
      return npc[rule.field].toLowerCase().includes(rule.value.toLowerCase())
    default: return false
  }
}

// Group projected anchors before any marker displacement. Merging by center
// keeps a chain of roadside NPCs from joining two distant cities.
export function cluster(points, distance, selected) {
  let current = points.map(p => ({...p, x:p.ax, y:p.ay, count:1, shared:true}))
  while (true) {
    const groups = []
    for (const p of current) {
      let closest, best = distance ** 2
      for (const g of groups) {
        const d = (p.x-g.x)**2 + (p.y-g.y)**2
        if (d < best) { closest = g; best = d }
      }
      if (!closest) {
        groups.push(p)
        continue
      }
      const g = closest
      g.shared &&= p.shared && g.x === p.x && g.y === p.y
      g.count += p.count
      if (p.npc.id === selected) g.npc = p.npc
      if (g.npc.id === selected) {
        // A gold group stays on the selected NPC's exact coordinates.
        if (p.npc.id === selected) { g.x = p.x; g.y = p.y }
      } else {
        g.x += (p.x-g.x) * p.count/g.count
        g.y += (p.y-g.y) * p.count/g.count
      }
    }
    // Center shifts can bring two groups within the same hit area.
    if (groups.length === current.length) return groups
    current = groups
  }
}

// Work in screen pixels, independent of pan. Probe successive rings around
// the true anchor. Only neighboring buckets can contain a colliding dot.
const offsets = [[0, 0]]
export function spread(points, gap) {
  const buckets = new Map()
  const key = (x, y) => x * 100000 + y
  const near = (x, y) => {
    const col = Math.floor(x / gap), row = Math.floor(y / gap)
    for (let i = col - 1; i <= col + 1; i++) {
      for (let j = row - 1; j <= row + 1; j++) {
        const bucket = buckets.get(key(i, j))
        if (bucket?.some(p => (x-p.x)**2 + (y-p.y)**2 < gap*gap * (1-1e-9))) return true
      }
    }
    return false
  }
  for (const point of points) {
    for (let n = 0; ; n++) {
      if (!offsets[n]) {
        const radius = Math.round(Math.sqrt(n / 3))
        for (let j = 0; j < radius * 6; j++) {
          const angle = j * Math.PI / (3 * radius)
          offsets.push([radius * Math.cos(angle), radius * Math.sin(angle)])
        }
      }
      const [dx, dy] = offsets[n]
      const x = point.ax + dx * gap, y = point.ay + dy * gap
      if (near(x, y)) continue
      point.x = x
      point.y = y
      const k = key(Math.floor(x / gap), Math.floor(y / gap))
      if (!buckets.has(k)) buckets.set(k, [])
      buckets.get(k).push(point)
      break
    }
  }
  return points
}
