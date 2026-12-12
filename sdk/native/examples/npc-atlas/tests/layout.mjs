import test from 'node:test'
import assert from 'node:assert/strict'
import {cluster, detailZoom, dotSize, matches, maxZoom, project, spread} from '../web/layout.js'

test('dot diameter shrinks from 10px to 2px at the merge threshold', () => {
  assert.equal(dotSize(maxZoom).radius,5)
  assert.equal(dotSize(detailZoom).radius,1)
  assert.equal(dotSize(1).radius,1)
  assert.equal(dotSize(Math.sqrt(maxZoom*detailZoom)).radius,3)
  for (let z=detailZoom; z<maxZoom; ++z) {
    assert.ok(dotSize(z).radius < dotSize(z+1).radius)
  }
})

test('shared doors allow 80% overlap even at subpixel spacing', () => {
  for (const z of [detailZoom, 7, 25, maxZoom]) {
    const {radius,gap} = dotSize(z)
    const points = spread(Array.from({length:5},()=>({ax:10000,ay:35000})),gap)
    assert.equal(points[0].x,10000)
    assert.equal(points[0].y,35000)
    for (const p of points.slice(1)) {
      const distance = Math.hypot(p.x-10000,p.y-35000)
      assert.ok(Math.abs(1-distance/(2*radius)-0.8)<1e-9)
    }
  }
})

test('wide views merge crowds at their true positions before staggering', () => {
  const crowd = Array.from({length:160}, (_,id) => ({npc:{id}, ax:50, ay:75}))
  const nearby = {npc:{id:160}, ax:60, ay:75}
  const isolated = {npc:{id:161}, ax:200, ay:95}
  const groups = cluster([...crowd,nearby,isolated],32)
  assert.deepEqual(groups.map(g => g.count),[161,1])
  assert.equal(groups[0].x,50+10/161)
  assert.equal(groups[0].shared,false)
  assert.equal(groups[1].x,isolated.ax)
  assert.equal(cluster(crowd,32)[0].shared,true)
  assert.deepEqual(cluster([],32),[])
})

test('zoom splits groups and the selected member anchors a merged marker', () => {
  const pair = [{npc:{id:1},ax:10,ay:30},{npc:{id:2},ax:25,ay:45}]
  const [group] = cluster(pair,32,2)
  assert.equal(group.count,2)
  assert.equal(group.npc.id,2)
  assert.deepEqual([group.x,group.y],[25,45])
  const zoomed = pair.map(p => ({...p,ax:p.ax*2,ay:p.ay*2}))
  assert.deepEqual(cluster(zoomed,32,2).map(p => p.count),[1,1])
})

test('a chain of roadside dots does not collapse into one marker', () => {
  const road = Array.from({length:30}, (_,id) => ({npc:{id},ax:20*id,ay:0}))
  const groups = cluster(road,32)
  assert.ok(groups.length > 1)
  assert.equal(groups.reduce((sum,g) => sum+g.count,0),road.length)
  assert.ok(groups.every((g,i) => !i || g.x-groups[i-1].x >= 32))
})

test('map projects cell bounds, with the north edge at the top', () => {
  const bounds = [-4096,8192,4096,-8192,512,1024]
  assert.deepEqual(project({x:-4096,y:8192},bounds),[0,0])
  assert.deepEqual(project({x:4096,y:-8192},bounds),[512,1024])
  assert.deepEqual(project({x:0,y:0},bounds),[256,512])
})

test('barter, class, service and process filters', () => {
  const npc = {role:'Publican',services:8208,tier:3,guard:0,essential:1}
  assert.ok(matches(npc,{field:'vendor'}))
  assert.ok(matches(npc,{field:'role',value:'PUBLIC'}))
  assert.ok(matches(npc,{field:'tier',value:'3'}))
  assert.ok(matches(npc,{field:'essential'}))
  assert.ok(!matches(npc,{field:'guard'}))
  assert.ok(!matches(npc,{field:'service',value:'16384'}))
  assert.ok(!matches({services:0x4000},{field:'vendor'}))
})

test('crowded entrances stay separated and first marker stays put', () => {
  const crowd = () => Array.from({length:160}, (_,i) => ({ax:50+i%2,ay:-15}))
  const points = spread(crowd(),12)
  assert.deepEqual(points,spread(crowd(),12))
  assert.equal(points[0].x,50)
  assert.equal(points[0].y,-15)
  for (let i=0;i<points.length;++i) for (const b of points.slice(i+1))
    assert.ok(Math.hypot(points[i].x-b.x,points[i].y-b.y) >= 11.999)
})
