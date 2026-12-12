import * as THREE from './three.module.min.js'
import { cluster, detailZoom, dotSize, maxZoom, project, spread } from './layout.js'

// The stock map is DXT5. Decode its opaque color layer once so the map
// also works on devices without S3TC support, including mobile browsers.
function decodeDDS(buffer) {
  const view = new DataView(buffer)
  const u32 = i => view.getUint32(i, true)
  const w = u32(16), h = u32(12), format = u32(84)
  if (u32(0) !== 0x20534444 || !w || !h || w > 8192 || h > 8192) throw Error('Invalid map DDS')
  const canvas = document.createElement('canvas')
  canvas.width = w
  canvas.height = h
  const ctx = canvas.getContext('2d')
  const image = ctx.createImageData(w, h)
  const out = image.data
  if (!format && u32(88) === 32) {
    const bgr = u32(92) === 0xff0000
    const src = new Uint8Array(buffer, 128, w * h * 4)
    for (let i = 0; i < out.length; i += 4) {
      out[i] = src[i + (bgr ? 2 : 0)]
      out[i+1] = src[i+1]
      out[i+2] = src[i + (bgr ? 0 : 2)]
      out[i+3] = 255
    }
  } else {
    if (![0x31545844, 0x33545844, 0x35545844].includes(format)) throw Error('Unsupported map DDS')
    const stride = format === 0x31545844 ? 8 : 16
    let at = 128 + stride - 8
    const colors = new Uint8Array(12)
    for (let y = 0; y < h; y += 4) for (let x = 0; x < w; x += 4, at += stride) {
      const a = view.getUint16(at, true), b = view.getUint16(at + 2, true)
      for (let k = 0; k < 2; ++k) {
        const v = k ? b : a
        colors[3*k] = (v >> 11) * 255 / 31
        colors[3*k+1] = ((v >> 5) & 63) * 255 / 63
        colors[3*k+2] = (v & 31) * 255 / 31
      }
      for (let k = 0; k < 3; ++k) {
        const p = colors[k], q = colors[k+3]
        const half = stride === 8 && a <= b
        colors[k+6] = half ? (p+q)/2 : (p*2+q)/3
        colors[k+9] = half ? 0 : (p+q*2)/3
      }
      let bits = u32(at+4)
      for (let i = 0; i < 16; ++i, bits >>>= 2) {
        const px = x + i%4, py = y + (i >> 2)
        if (px >= w || py >= h) continue
        const dst = 4 * (py*w+px), src = 3 * (bits & 3)
        out[dst] = colors[src]
        out[dst+1] = colors[src+1]
        out[dst+2] = colors[src+2]
        out[dst+3] = 255
      }
    }
  }
  // Ignore black block padding below the artwork without stretching the map.
  let bottom = h
  while (bottom > h/2) {
    let black = true
    for (let i = (bottom-1)*w*4; i < bottom*w*4; i += 4) {
      if (out[i]+out[i+1]+out[i+2] > 24) { black = false; break }
    }
    if (!black) break
    --bottom
  }
  canvas.height = bottom
  ctx.putImageData(image, 0, 0)
  return canvas
}

const get = id => document.getElementById(id)
const container = get('map'), canvas = get('land'), marks = get('marks'), ctx = marks.getContext('2d')
const scene = new THREE.Scene()
const camera = new THREE.OrthographicCamera(-1, 1, 1, -1, 0.1, 10)
camera.position.z = 1
const gl = canvas.getContext('webgl2', {alpha: true})
const renderer = gl && new THREE.WebGLRenderer({canvas, context: gl, alpha: true})
const fallback = !gl && canvas.getContext('2d')
let material, surface, source, bounds, people = [], selected, hovered, choose, drag
let w = 0, h = 0, scale = 1, cx = 0, cy = 0, fitScale = 1, ratio = 1
let points = [], drawnLabels = [], dirty = false, pending = false, landDirty = true, size = dotSize(1)
const left = () => w/2 - cx*scale
const top = () => h/2 - cy*scale
const mapHeight = () => source ? bounds[4] * source.height/source.width : bounds[5]
const groupRadius = p => 8 + 2 * String(p.count).length

// Move only the player overlay on each stream tick. Map changes reproject
// the latest pose even when the player is standing still.
const marker = get('player')
let player
function drawPlayer() {
  marker.toggleAttribute('hidden', !player || !bounds)
  if (!player || !bounds) return
  const [x,y] = project(player, bounds)
  marker.style.transform = `translate3d(${x*scale+left()}px,${y*scale+top()}px,0) rotate(${player.heading}rad)`
}

const stream = new EventSource('/player')
stream.onmessage = event => {
  const next = JSON.parse(event.data)
  if (next?.x === player?.x && next?.y === player?.y && next?.heading === player?.heading) return
  player = next
  drawPlayer()
}
stream.onerror = () => {
  player = null
  drawPlayer()
}

export function setTexture(bytes) {
  source = decodeDDS(bytes)
  material?.map.dispose()
  material?.dispose()
  if (surface) {
    surface.geometry.dispose()
    scene.remove(surface)
  } else if (bounds && !selected) fit()
  const texture = new THREE.CanvasTexture(source)
  texture.colorSpace = THREE.SRGBColorSpace
  material = new THREE.MeshBasicMaterial({map:texture})
  surface = new THREE.Mesh(new THREE.PlaneGeometry(1, 1), material)
  scene.add(surface)
  get('notice').hidden = true
  schedule(true, true)
}

export function updateMap(data, map, id, onSelect) {
  people = data
  selected = id
  choose = onSelect
  if (!bounds || map.some((x,i) => x !== bounds[i])) {
    bounds = map
    fit()
  }
  schedule(true)
}

function schedule(rebuild = false, land = false) {
  dirty ||= rebuild
  landDirty ||= land
  if (!pending) requestAnimationFrame(draw)
  pending = true
}

function resize() {
  const zoom = scale / fitScale
  ratio = Math.min(2, devicePixelRatio || 1)
  w = container.clientWidth
  h = container.clientHeight
  if (!w || !h) return
  marks.width = canvas.width = Math.round(w * ratio)
  marks.height = canvas.height = Math.round(h * ratio)
  renderer?.setSize(canvas.width, canvas.height, false)
  ctx.setTransform(ratio,0,0,ratio,0,0)
  if (bounds) {
    fitScale = Math.min(w/bounds[4], h/mapHeight())
    scale = fitScale * zoom
  }
  schedule(true, true)
}

function fit() {
  if (!bounds) return
  hovered = null
  cx = bounds[4]/2
  cy = mapHeight()/2
  scale = fitScale = Math.min(w/bounds[4], h/mapHeight())
  schedule(true, true)
}

export function focusNpc(npc) {
  if (!bounds || !npc.kind) return
  const [x,y] = project(npc, bounds)
  cx = x
  cy = y
  scale = Math.max(fitScale*(detailZoom + 1), scale)
  hovered = null
  schedule(true, true)
}

function zoom(factor, x = w/2, y = h/2) {
  hovered = null
  const before = scale
  scale = Math.max(fitScale, Math.min(maxZoom*fitScale, scale*factor))
  cx += (x-w/2) * (1/before - 1/scale)
  cy += (y-h/2) * (1/before - 1/scale)
  schedule(true, true)
}

function rebuild() {
  const zoom = scale/fitScale
  const visible = []
  for (const npc of people) {
    if (!npc.kind) continue
    const [x,y] = project(npc, bounds)
    const ax = x*scale, ay = y*scale
    if (ax+left() < -350 || ax+left() > w+350 || ay+top() < -350 || ay+top() > h+350) continue
    visible.push({npc, ax, ay})
  }
  // The selected marker always keeps its true anchor.
  visible.sort((a,b) => (b.npc.id === selected) - (a.npc.id === selected) || a.npc.id-b.npc.id)
  size = dotSize(zoom)
  if (zoom < detailZoom) {
    const distance = Math.max(32, Math.min(52, bounds[4]*fitScale/20) / Math.pow(zoom, 0.3))
    points = cluster(visible, distance, selected)
    return
  }
  points = spread(visible, size.gap)
}

function draw() {
  pending = false
  if (!bounds || !w || !h) return
  cx = Math.max(0, Math.min(bounds[4], cx))
  cy = Math.max(0, Math.min(bounds[5], cy))
  drawPlayer()
  if (landDirty && source) {
    // Pixel coordinates inside the unscaled texture match the menu's usable
    // width/height. The retail DDS has unused pixels below the map.
    const width = bounds[4], height = mapHeight()
    if (renderer) {
      surface.scale.set(width, height, 1)
      surface.position.set(width/2, -height/2, 0)
      camera.position.set(cx,-cy,1)
      Object.assign(camera, {left:-w/(2*scale), right:w/(2*scale), top:h/(2*scale), bottom:-h/(2*scale)})
      camera.updateProjectionMatrix()
      renderer.render(scene,camera)
    } else {
      fallback.setTransform(ratio,0,0,ratio,0,0)
      fallback.clearRect(0,0,w,h)
      fallback.drawImage(source,left(),top(),width*scale,height*scale)
    }
    landDirty = false
  }
  if (dirty) rebuild()
  dirty = false
  ctx.clearRect(0,0,w,h)
  const onScreen = []
  for (const p of points) {
    // Centers can be less than one CSS pixel apart just before merging.
    p.sx = p.x+left()
    p.sy = p.y+top()
    if (p.sx >= -16 && p.sx < w+16 && p.sy >= -16 && p.sy < h+16) onScreen.push(p)
  }
  const labels = get('labels').value
  drawnLabels = []
  const labelRows = new Map()
  ctx.textAlign = 'center'
  ctx.textBaseline = 'middle'
  ctx.font = '600 12px "Segoe UI", sans-serif'
  for (const p of onScreen) {
    const hot = p.npc.id === selected || p.npc.id === hovered
    if (p.count > 1 && !hot) continue
    if (!hot && labels === 'Off') continue
    const text = p.count > 1 && p.npc.id !== selected
      ? (p.shared && p.npc.place ? p.npc.place + ' · ' : '') + p.count + ' NPCs · Zoom in'
      : p.npc.name
    // Stack clickable names at a shared entrance without moving the dots.
    const anchor = p.npc.x + ',' + p.npc.y
    const row = labelRows.get(anchor) || 0
    labelRows.set(anchor,row+1)
    const width = Math.ceil(ctx.measureText(text).width) + 12
    const x = Math.max(2, Math.min(w-width-2, Math.round(p.sx-width/2)))
    const offset = (p.count > 1 ? groupRadius(p)+8 : 12) + Math.floor(row/2)*24
    const baseY = p.count > 1 ? p.sy : p.ay + top()
    const below = baseY < 34 ? row%2 === 0 : row%2 === 1
    const y = Math.round(below ? baseY + offset : baseY - 20 - offset)
    const overlaps = box => box.x < x+width+5 && x < box.x+box.width+5 && Math.abs(y-box.y)<24
    if (!hot && labels === 'Auto' && (y<0 || y+20>h || drawnLabels.some(overlaps) ||
      onScreen.some(q => {
        const r = q.count > 1 ? groupRadius(q)+3 : 6
        return q.sx > x-r && q.sx < x+width+r && q.sy > y-r && q.sy < y+20+r
      }))) continue
    drawnLabels.push({x,y,width,p,hot,text})
  }
  ctx.font = 'bold 11px "Segoe UI", sans-serif'
  // Paint the selected NPC last so its gold center survives overlapping dots.
  const priority = p => p.npc.id === selected ? 2 : p.npc.id === hovered ? 1 : 0
  for (const p of onScreen.sort((a,b) => priority(a)-priority(b))) {
    const focus = p.npc.id === selected, hot = focus || p.npc.id === hovered
    const factor = p.count > 1 ? 1 : size.radius / 5
    const r = p.count > 1 ? groupRadius(p) : hot ? 6.5*factor : size.radius
    if (hot) {
      ctx.strokeStyle = focus ? '#7a4b0a' : '#113850'
      ctx.lineWidth = 1.5
      ctx.beginPath(); ctx.arc(p.sx,p.sy,r+3.5,0,2*Math.PI); ctx.stroke()
    }
    ctx.beginPath()
    ctx.arc(p.sx,p.sy,r,0,2*Math.PI)
    ctx.fillStyle = focus ? '#ffb619' : p.count > 1 ? '#095a9c' : '#087eea'
    ctx.strokeStyle = focus ? '#fff1b7' : '#e3f4ff'
    ctx.lineWidth = (hot ? 2 : 1.1)*factor
    ctx.shadowColor = '#271806'
    ctx.shadowBlur = 3*ratio*factor
    ctx.fill()
    ctx.shadowBlur = 0
    ctx.stroke()
    if (p.count > 1) {
      ctx.fillStyle = focus ? '#382600' : '#fff'
      ctx.fillText(String(p.count),p.sx,p.sy)
    }
  }
  // Priority labels are painted last, including the hovered name in dense cities.
  ctx.font = '600 12px "Segoe UI", sans-serif'
  for (let i=drawnLabels.length-1; i>=0; --i) {
    const {x,y,width,p,hot,text} = drawnLabels[i]
    const gold = p.npc.id === selected
    ctx.fillStyle = gold ? '#ffd273' : hot ? '#152029' : '#18242cde'
    ctx.beginPath()
    ctx.roundRect(x, y, width, 20, 4)
    ctx.fill()
    ctx.fillStyle = gold ? '#382600' : '#fffaf0'
    ctx.fillText(text, x + width/2, y + 10)
  }
}

function hit(e) {
  for (const label of drawnLabels) {
    if (e.offsetX >= label.x && e.offsetX <= label.x+label.width &&
        e.offsetY >= label.y && e.offsetY <= label.y+20) return label.p
  }
  let dist = Infinity, found
  for (const p of points) {
    const d = Math.hypot(e.offsetX-p.sx,e.offsetY-p.sy)
    if (d < dist && d <= (p.count > 1 ? groupRadius(p)+3 : 12)) { dist = d; found = p }
  }
  return found
}
marks.addEventListener('pointerdown', e => {
  if (e.button !== 0) return
  container.focus({preventScroll:true})
  marks.setPointerCapture(e.pointerId)
  drag = {x:e.clientX, y:e.clientY, cx, cy, moved:false}
})
marks.addEventListener('pointermove', e => {
  if (drag) {
    const dx = e.clientX-drag.x, dy = e.clientY-drag.y
    if (!drag.moved && Math.hypot(dx,dy) < 3) return
    drag.moved = true
    marks.classList.add('drag')
    hovered = null
    cx = drag.cx - dx/scale
    cy = drag.cy - dy/scale
    schedule(true,true)
  } else {
    const id = hit(e)?.npc.id
    if (id !== hovered) {
      hovered = id
      marks.style.cursor = id ? 'pointer' : ''
      schedule()
    }
  }
})
marks.addEventListener('pointerup', e => {
  if (drag && !drag.moved) {
    const marker = hit(e)
    if (marker?.count > 1) {
      cx = marker.x/scale
      cy = marker.y/scale
      scale = Math.min(scale * (marker.shared ? detailZoom+1 : 2.5), fitScale*(detailZoom+1))
      hovered = null
      schedule(true, true)
    } else if (marker) choose(marker.npc.id)
  }
  drag = null
  marks.classList.remove('drag')
})
marks.addEventListener('lostpointercapture', () => { drag = null; marks.classList.remove('drag') })
marks.addEventListener('pointerleave', () => { hovered = null; schedule() })
marks.addEventListener('wheel', e => {
  e.preventDefault()
  zoom(Math.exp(-Math.sign(e.deltaY)*0.22),e.offsetX,e.offsetY)
}, {passive:false})
window.addEventListener('keydown', e => {
  if (e.altKey || e.metaKey || e.ctrlKey || e.target.matches('input,select,textarea') || document.querySelector('dialog[open]')) return
  const pan = {ArrowUp:[0,-1], ArrowDown:[0,1], ArrowLeft:[-1,0], ArrowRight:[1,0]}[e.key]
  if (pan) {
    cx += pan[0]*55/scale
    cy += pan[1]*55/scale
    schedule(true,true)
  } else if (e.key === 'Home') fit()
  else if (e.key === '+' || e.key === '=') zoom(1.4)
  else if (e.key === '-') zoom(1/1.4)
  else return
  e.preventDefault()
})
get('fitMap').onclick = fit
get('zoomIn').onclick = () => zoom(1.4)
get('zoomOut').onclick = () => zoom(1/1.4)
get('labels').onchange = () => schedule()
resize()
new ResizeObserver(resize).observe(container)
