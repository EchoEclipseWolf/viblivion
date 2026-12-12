import {setTexture, updateMap, focusNpc} from './map.js'
import {matches} from './layout.js'

const $ = id => document.getElementById(id)
const tiers = ['High', 'Middle-high', 'Middle-low', 'Low']
const places = ['Unmapped', 'Wilderness', 'Town', 'Entrance']
const attributes = ['Strength','Intelligence','Willpower','Agility','Speed','Endurance','Personality','Luck']
const skills = ['Armorer','Athletics','Blade','Block','Blunt','Hand to Hand','Heavy Armor','Alchemy','Alteration',
  'Conjuration','Destruction','Illusion','Mysticism','Restoration','Acrobatics','Light Armor','Marksman',
  'Mercantile','Security','Sneak','Speechcraft']
const services = [['Training',0x4000], ['Repair',0x20000], ['Recharge',0x10000], ['Spells',0x800]]
const presets = [
  {title:'Vendors', field:'vendor'}, {title:'Guards', field:'guard'}, {title:'Essential', field:'essential'}
]
const rules = new Set()
const form = $('categoryForm'), fields = form.elements
const number = n => n.toLocaleString('en-US')
const hex = n => n.toString(16).toUpperCase().padStart(8,'0')
const place = n => n.place || (n.kind ? 'Cyrodiil' : 'Unknown location')
const icon = id => '<svg aria-hidden="true"><use href="#' + id + '"/></svg>'
const esc = s => String(s).replace(/[&<>"']/g, c => ({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]))
const pause = ms => new Promise(resolve => setTimeout(resolve, ms))
const key = 'npc-atlas.categories.v1'
let custom = []
try {
  custom = JSON.parse(localStorage.getItem(key) || '[]').filter(c =>
    c && typeof c.title === 'string' && typeof c.value === 'string' && typeof c.field === 'string')
} catch {}
let npcs = [], filtered = [], bounds, selected, detail, direction = 1, textureReady = false
let byId = new Map(), entries = new Map(), lastInfo = '', request = 0, online = false

function categories() {
  const area = $('categories')
  area.replaceChildren()
  for (const c of [...presets,...custom]) {
    const button = document.createElement('button')
    button.setAttribute('aria-pressed',rules.has(c))
    if (presets.includes(c)) button.innerHTML = icon(c.field)
    button.append(c.title)
    button.onclick = () => {
      if (rules.has(c)) rules.delete(c)
      else rules.add(c)
      button.setAttribute('aria-pressed',rules.has(c))
      render(true)
    }
    if (presets.includes(c)) area.append(button)
    else {
      const group = document.createElement('div')
      group.className = 'custom'
      const remove = document.createElement('button')
      remove.textContent = '×'
      remove.setAttribute('aria-label','Remove ' + c.title)
      remove.onclick = () => {
        rules.delete(c)
        custom = custom.filter(x => x !== c)
        saveCategories()
      }
      group.append(button,remove)
      area.append(group)
    }
  }
  const add = document.createElement('button')
  add.className = 'add'
  add.textContent = '+ Add'
  add.onclick = () => { form.reset(); fields.field.onchange(); $('categoryDialog').showModal() }
  area.append(add)
}
function saveCategories() {
  try { localStorage.setItem(key,JSON.stringify(custom)) } catch {}
  categories()
  render(true)
}
fields.field.onchange = () => {
  const field = fields.field.value
  const options = field === 'tier' ? tiers.map((t,i) => [t,i]) : field === 'service' ? services : []
  fields.query.hidden = fields.query.disabled = !!options.length
  fields.choice.hidden = !options.length
  fields.query.value = ''
  fields.query.type = field === 'level' ? 'number' : 'text'
  fields.query.min = '0'
  fields.query.placeholder = {role:'Publican',name:'Guard',place:'Bruma',level:'10'}[field] || ''
  fields.choice.replaceChildren(...options.map(([label,value]) => new Option(label,value)))
}
form.onsubmit = e => {
  e.preventDefault()
  const c = {title:fields.title.value.trim(), field:fields.field.value,
    value:fields.query.disabled ? fields.choice.value : fields.query.value.trim()}
  if (!c.title || !c.value) return
  custom.push(c)
  rules.add(c)
  $('categoryDialog').close()
  saveCategories()
}
$('cancel').onclick = () => $('categoryDialog').close()
$('clear').onclick = () => { rules.clear(); $('searchBox').value = ''; categories(); render(true) }
$('sort').onclick = () => {
  direction *= -1
  $('sort').textContent = direction === 1 ? 'A–Z ↓' : 'Z–A ↑'
  render(true)
}
$('searchBox').oninput = () => render(true)

function row(n) {
  let el = entries.get(n.id)
  if (!el) {
    el = document.createElement('button')
    el.className = 'row'
    el.onclick = () => select(n.id)
    entries.set(n.id,el)
  }
  const role = presets.find(c => matches(n,c))?.field
  const html = '<span class="avatar ' + (role ? 'special' : '') + '">' + icon(role || 'person') + '</span>' +
    '<span class="copy"><strong>' + esc(n.name) + '</strong><small>' + esc(place(n)) +
    (n.kind ? '' : ' · Unmapped') + '</small></span><span class="level">Lv. ' + n.level + '</span>'
  if (el.markup !== html) {
    el.innerHTML = el.markup = html
    el.title = n.name + ' · ' + place(n) + ' · ' + hex(n.id)
  }
  const active = String(selected === n.id)
  if (el.getAttribute('aria-pressed') !== active) el.setAttribute('aria-pressed',active)
  return el
}

function render(resetScroll = false) {
  const text = $('searchBox').value.trim().toLowerCase()
  const active = [...rules]
  filtered = npcs.filter(n => (!text || n.search.includes(text)) && (!active.length || active.some(c => matches(n,c))))
  if (direction < 0) filtered.reverse()
  if (selected && !filtered.some(n => selected === n.id)) selected = detail = null
  $('clear').style.visibility = text || active.length ? 'visible' : 'hidden'
  $('count').textContent = number(filtered.length)
  const list = $('list')
  const nodes = filtered.map(row)
  if (!nodes.length) {
    list.innerHTML = '<p class="empty">' + (text || active.length ? 'No matching NPCs.' : 'Waiting for NPCs…') + '</p>'
  } else if (nodes.length !== list.childElementCount || nodes.some((el,i) => el !== list.children[i])) {
    const scroll = list.scrollTop
    list.replaceChildren(...nodes)
    list.scrollTop = scroll
  }
  if (resetScroll) list.scrollTop = 0
  if (bounds) updateMap(filtered, bounds, selected, select)
  updateInfo()
}

function select(id) {
  if (id !== selected) detail = null
  selected = id
  render()
  if (selected) {
    const npc = byId.get(selected)
    focusNpc(npc)
    entries.get(selected)?.scrollIntoView({block:'nearest'})
    if (matchMedia('(max-width:650px)').matches) $('map').scrollIntoView()
    refreshDetails()
  }
}
$('close').onclick = () => select(null)
window.addEventListener('keydown', e => {
  if (e.key === 'Escape' && !$('categoryDialog').open && !$('controls').matches(':popover-open')
      && !e.target.matches('input,select')) select(null)
})

const section = (title,body) => '<section class="block"><h2>' + title + '</h2>' + body + '</section>'
const pairs = rows => '<dl>' + rows.map(([k,v]) => '<dt>' + esc(k) + '</dt><dd>' + esc(v) + '</dd>').join('') + '</dl>'
const values = (labels, nums) => pairs(labels.map((label,i) => [label,nums[i]]))
function overview() {
  const mapped = filtered.filter(n => n.kind).length
  const bars = tiers.map((tier,i) => {
    const count = filtered.filter(n => n.tier === i).length
    return '<div class="distribution"><div class="line">' + tier + '<span>' + number(count) +
      '</span></div><div class="bar"><div style="width:' + (count / (filtered.length || 1) * 100) + '%"></div></div></div>'
  }).join('')
  return '<div class="overview"><svg class="seal"><use href="#compass"/></svg><div><h3>Cyrodiil</h3><p>' +
    number(mapped) + ' of ' + number(filtered.length) + ' NPCs mapped</p></div></div>' +
    '<p>Click a number to zoom in on nearby NPCs. Select a dot or list entry to inspect an NPC.</p>' +
    section('Process levels',bars) + section('Locations',pairs(places.map((label,i) =>
      [label,number(filtered.filter(n => n.kind === i).length)]).reverse())) +
    '<p>Interior dots mark exterior entrances. NPCs without a known route to Cyrodiil stay in the list.</p>'
}

function profile(n) {
  const tags = [...presets,...custom].filter(c => matches(n,c)).map(c => c.title)
  if (n.dead) tags.push('Dead')
  const d = detail
  const ai = [['Process level',tiers[n.tier]],['Package type',d?.type || '—'],
    ['Package',d?.package || (d?.packageId ? hex(d.packageId) : '—')]]
  return '<h3 class="name">' + esc(n.name) + '</h3><p>Level ' + n.level + (n.role ? ' · ' + esc(n.role) : '') +
    '</p><div class="badges">' + tags.map(t => '<span>' + esc(t) + '</span>').join('') +
    '</div><div class="location">' + icon('pin') + '<span>' + esc(place(n)) +
    (n.kind === 3 ? ' · Entrance' : n.kind === 2 ? ' · Town' : '') + '</span></div>' +
    (n.kind ? '<button id="focus">' + icon('locate') + 'Center on map</button>' : '<p>No known Cyrodiil position.</p>') +
    (d ? '<div class="vitals">' + ['Health','Magicka','Fatigue'].map((k,i) =>
      '<div>' + d.vitals[i] + '<small>' + k + '</small></div>').join('') + '</div>' :
      '<p>' + (d === false ? 'Current values unavailable' : 'Reading current values…') + '</p>') +
    section('Behavior',pairs(ai)) +
    (d ? section('Attributes',values(attributes,d.attributes)) + section('Skills',values(skills,d.skills)) : '') +
    section('Records',pairs([['Reference',hex(n.id)],['Base',hex(n.base)],['Cell',hex(n.cell)]]))
}

function updateInfo() {
  const npc = byId.get(selected)
  const html = npc ? profile(npc) : overview()
  if (html === lastInfo) return
  lastInfo = html
  $('infoTitle').textContent = npc ? 'NPC details' : 'Overview'
  $('close').hidden = !npc
  $('info').classList.toggle('selected',!!npc)
  const area = $('details')
  const scroll = area.lastId === selected ? area.scrollTop : 0
  area.innerHTML = html
  area.scrollTop = scroll
  area.lastId = selected
  if ($('focus')) $('focus').onclick = () => focusNpc(npc)
}

async function read(url, binary = false) {
  for (let attempt=0; attempt<25; ++attempt) {
    const response = await fetch(url, {signal:AbortSignal.timeout(6000)})
    if (response.status === 202) { await pause(65); continue }
    if (!response.ok) throw Error('Unavailable')
    return binary ? response.arrayBuffer() : response.json()
  }
  throw Error('No game frames')
}

async function refreshDetails() {
  const id = selected, token = ++request
  let next
  try { next = await read('/npc/' + id) } catch { next = false }
  if (id === selected && token === request) { detail = next; updateInfo() }
}

async function loadTexture() {
  try {
    setTexture(await read('/map.dds',true))
    textureReady = true
  } catch {
    $('notice').textContent = 'Map texture unavailable. Check the NPC Atlas log.'
    $('notice').hidden = false
  }
}

const collator = new Intl.Collator('en',{sensitivity:'base'})
async function poll() {
  let delay = 1000
  const start = performance.now()
  try {
    const data = await read('/npcs.json')
    delay = data.interval
    if (!online && !textureReady) loadTexture()
    online = true
    $('status').className = 'online'
    $('status').textContent = 'Live'
    $('rate').textContent = number(delay) + ' ms'
    npcs = data.npcs
    bounds = data.map
    if (!(bounds[4] && bounds[5])) throw Error('Missing world')
    byId = new Map()
    for (const n of npcs) {
      n.search = [n.name,n.role,place(n),hex(n.id),hex(n.base)].join(' ').toLowerCase()
      byId.set(n.id,n)
    }
    for (const id of entries.keys()) if (!byId.has(id)) entries.delete(id)
    npcs.sort((a,b) => collator.compare(a.name,b.name) || a.id-b.id)
    render()
    if (selected) refreshDetails()
  } catch {
    online = textureReady = false
    $('status').className = ''
    $('status').textContent = 'Reconnecting'
    $('notice').hidden = false
    $('notice').textContent = 'Waiting for the game. Showing last known positions.'
  }
  setTimeout(poll,Math.max(100,delay - (performance.now()-start)))
}
categories()
render()
poll()
