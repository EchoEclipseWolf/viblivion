// The two compute passes share only device-local buffers. The draw count
// occupies the first four words of Visible, a VkDrawIndirectCommand.
static const char kSnowFrame[] = R"snow(
layout(std140, binding=0) uniform SnowFrame {
    vec4 anchor, wind, radius, amount;
    uvec4 options, stepId;
    vec4 clockTime, eye, right, up, forward, depth, viewport;
    vec4 grid[4];
    vec4 terrain[576];
    vec4 walls[256];
    vec4 edges[128];
} f;
struct Flake {
    vec4 pos;      // world position, remaining lifetime
    vec4 vel;      // velocity, age
    vec4 plane;    // wall normal XY, plane offset, time in eddy
    vec4 aux;      // local floor, time at cliff, size, seed
    vec4 bounds;   // top, tangent range, support (1 measured, 2 depth, negative = free flight after lip)
};
struct Sprite {
    vec4 clip;
    vec4 axes;     // half-width vector, half-length vector in NDC
    vec4 tint;     // negative alpha selects the tapered path kernel
};
#ifndef SNOW_VERTEX
layout(std430, binding=1) buffer Particles { Flake particles[]; };
#else
readonly
#endif
layout(std430, binding=2) buffer Visible {
    uint vertices, instances, firstVertex, firstInstance;
    uint held, visibleHeld, distant, depthHits;
    Sprite sprites[];
};
#ifndef SNOW_VERTEX
layout(std430, binding=3) buffer Wind { vec4 cells[]; };
struct Patch {
    ivec2 key;
    float loose;
    uint settled;
    uint moving;
    float opacity;
};
layout(std430, binding=4) buffer Surface { Patch patches[]; };
int patchIndex(int level, ivec2 key) {
    ivec2 p=key-ivec2(floor(vec2(key)/24.0))*24;
    return level*576+p.y*24+p.x;
}
const float tau = 6.28318531;
int side() { return 16 + int(f.options.y) * 8; }
int layers() { return 4 + int(f.options.y) * 3; }
int levelAt(float r) {
    int l = r <= 768.0 ? 0 : r <= 1536.0 ? 1 : r <= 3072.0 ? 2 : 3;
    return min(l, int(f.stepId.w)-1);
}
float node(int l, ivec2 ij) {
    ivec2 p = clamp(ij, ivec2(0), ivec2(23));
    int index = p.x + p.y * 24;
    return f.terrain[l*144+(index>>2)][index&3];
}
float groundAt(int l, vec2 xy) {
    vec2 uv = clamp((xy-f.grid[l].xy)/f.grid[l].z, vec2(0), vec2(22.999));
    ivec2 p = ivec2(uv);
    vec2 a = fract(uv);
    vec4 z = vec4(node(l,p), node(l,p+ivec2(1,0)), node(l,p+ivec2(0,1)), node(l,p+ivec2(1,1)));
    float nearest = z[int(a.x+.5)+2*int(a.y+.5)];
    if (nearest < -1.e10) {
        nearest = max(max(z.x,z.y),max(z.z,z.w));
        if (nearest < -1.e10) return f.anchor.z;
    }
    // Interpolate sloped ground, but never make a ramp from street to roof.
    z = mix(vec4(nearest), z, lessThan(abs(z-nearest), vec4(f.grid[l].z*.88)));
    return mix(mix(z.x,z.y,a.x),mix(z.z,z.w,a.x),a.y);
}
int wallAt(vec2 xy) {
    ivec2 p = ivec2(floor((xy-f.grid[0].xy)/80.0 + .5)) - 4;
    if (any(lessThan(p,ivec2(0))) || any(greaterThan(p,ivec2(15)))) return -1;
    int i=p.y*16+p.x;
    return dot(f.walls[i].zw,f.walls[i].zw)>.5 ? i : -1;
}
// Ground and lip in world Z, then signed distances along the tangent.
// Limit the reach of an isolated hit on a post or a convex rock.
vec4 wallRange(int i) {
    vec4 pair=f.edges[i>>1];
    vec2 e=(i&1)==0 ? pair.xy : pair.zw;
    float bottom=node(0,ivec2(i%16,i/16)+4);
    int sides=int(e.y);
    return vec4(bottom,e.x,(sides&1)!=0 ? -54.0 : -10.0,(sides&2)!=0 ? 54.0 : 10.0);
}
vec4 projectPoint(vec3 p) {
    vec3 d = p - f.eye.xyz;
    float z = dot(d,f.forward.xyz);
    return vec4(dot(d,f.right.xyz)*f.right.w + z*f.eye.w,
                dot(d,f.up.xyz)*f.up.w + z*f.forward.w, z*f.depth.x+f.depth.y,z);
}
#endif
)snow";

static const char kSnowWind[] = R"snow(
layout(local_size_x=128) in;
// The first 2304 threads also advance the snow lying on the ground. Each
// world cell has exactly one writer here, before the integration dispatch.
void surface(int id) {
    int l=id/576;
    if (l>=int(f.stepId.w)) return;
    ivec2 ij=ivec2(id%24,(id/24)%24);
    float pitch=f.grid[l].z;
    vec2 xy=f.grid[l].xy+vec2(ij)*pitch;
    ivec2 key=ivec2(round(xy/pitch));
    int j=patchIndex(l,key);
    float supply=.83, opacity=1.0;
    float area=pitch*pitch;
    float expected=max(1.0,.27*float(f.stepId.y)*area/(3.14159*pow(max(f.radius.x,f.radius.y),2.0)));
    if (f.stepId.z>0u && all(equal(patches[j].key,key))) {
        supply=patches[j].loose;
        // Settling contributes to local supply. Spread the contribution
        // over the cell area and normalize it against the active budget.
        supply+=min(.06,.004*float(patches[j].settled)/expected);
        float crowd=float(patches[j].moving)/max(12.0,3.0*expected);
        float target=inversesqrt(max(1.0,crowd));
        opacity=mix(patches[j].opacity,target,1.0-exp(-f.anchor.w*7.0));
    }
    vec2 q=xy-f.clockTime.yz*.78;
    vec2 dir=normalize(f.wind.xy);
    float wave=sin(dot(q,dir)*.0052+.0017*dot(q,vec2(-dir.y,dir.x)));
    float shear=clamp((length(f.wind.xy)*(.58+.21*f.wind.z*wave)-105.0)/365.0,.0,1.65);
    float erosion=.28*shear*shear*supply;
    supply=clamp(supply+f.anchor.w*(.092*f.wind.w-erosion),.0,1.0);
    patches[j]=Patch(key,supply,0u,0u,opacity);
}
void main() {
    int n=side(), h=layers(), id=int(gl_GlobalInvocationID.x);
    surface(id);
    int level=id/(n*n*h);
    if (level > levelAt(f.radius.y)) return;
    ivec2 ij = ivec2(id%n,(id/n)%n);
    vec2 xy = f.grid[level].xy + vec2(ij)*(23.0/float(n-1))*f.grid[level].z;
    float height = float((id/(n*n))%h)*f.radius.w/float(h-1);
    float base = groundAt(level,xy);
    vec2 dir = normalize(f.wind.xy), sideDir = vec2(-dir.y,dir.x);
    float speed = length(f.wind.xy);
    // Wind travels in world coordinates. Different wavelengths and advection
    // speeds produce gust fronts, with vertical shear and crosswind roll.
    vec2 q = xy - f.clockTime.yz*.78;
    float t = f.clockTime.x;
    float a = dot(q,dir)*.0052 + .0017*dot(q,sideDir) + height*.006;
    float b = dot(q,sideDir)*.012 + sin(.39*t + dot(xy,dir)*.003) - height*.007;
    float c = dot(xy-f.clockTime.yz*.49,dir)*.017 - .9*b + t*.39;
    float gust = (.36*sin(a) + .22*cos(.7*a+b) + .14*sin(c))*f.wind.z;
    gust /= 1.0+.44*abs(gust);
    float rough = max(.35, 1.0-.65*exp(-height/62.0));
    float advance = max(.11,1.0+gust)*rough;
    float crosswind = (.13*sin(b+.44*a) + .08*cos(c))*f.wind.z;
    float lift = (.10*cos(b)+.061*sin(c-a))*f.wind.z + max(gust,0.0)*.29;
    float shelter = 0.0;
    if (distance(xy,f.anchor.xy) < f.radius.z + f.grid[level].z) {
        float pitch = f.grid[level].z;
        float front = groundAt(level,xy+dir*pitch)-base;
        float behind = groundAt(level,xy-dir*pitch*1.5)-base;
        float block = smoothstep(18.0,115.0,front-height);
        shelter = smoothstep(18.0,165.0,behind-height);
        if (level==0) {
            int i=wallAt(xy);
            if (i>=0) {
                vec4 face=f.walls[i], span=wallRange(i);
                float gap = dot(xy-face.xy,face.zw);
                float across=dot(xy-face.xy,vec2(-face.w,face.z));
                float side=1.0-smoothstep(0.0,28.0,max(span.z-across,across-span.w));
                float room=span.y-(base+height);
                float vertical=smoothstep(0.0,clamp((span.y-span.x)*.5,12.0,72.0),room);
                float pressure=gap<0.0 ? 0.0 : side*vertical*(1.0-smoothstep(0.0,210.0,gap));
                block=max(block,pressure);
                crosswind += pressure*.33*dot(face.zw,sideDir);
            }
        }
        advance *= (1.0-.61*block)*(1.0-.76*shelter);
        crosswind += .21*shelter*cos(b+2.7*t);
        lift += .29*block + .1*shelter*sin(b+3.1*t);
        if (abs(front)<pitch*.8) lift += .64*clamp(front/pitch,-.6,.7)*exp(-height/120.0);
    }
    cells[id]=vec4((dir*advance+sideDir*crosswind)*speed,lift*speed,shelter);
}
)snow";

static const char kSnowContact[] = R"snow(
layout(local_size_x=128) in;
uint mixBits(uint x) {
    x ^= x >> 16; x *= 0x7feb352du;
    x ^= x >> 15; x *= 0x846ca68bu;
    return x ^ (x >> 16);
}
float hash(uint i) { return float(mixBits(i)>>8)*5.96046448e-8; }
vec4 layerSample(int start, int n, vec2 a) {
    return mix(mix(cells[start],cells[start+1],a.x),mix(cells[start+n],cells[start+n+1],a.x),a.y);
}
vec4 flowAt(int l, vec2 xy, float h) {
    int n = side(), m = layers();
    vec3 uvw = clamp(vec3((xy-f.grid[l].xy)/(23.0*f.grid[l].z),h/f.radius.w),
                     vec3(0),vec3(.99999))*vec3(n-1,n-1,m-1);
    ivec3 p = ivec3(uvw);
    int start = ((l*m+p.z)*n+p.y)*n+p.x;
    vec3 a = fract(uvw);
    return mix(layerSample(start,n,a.xy),layerSample(start+n*n,n,a.xy),a.z);
}
#ifdef DEPTH_CONTACTS
layout(binding=5) uniform sampler2D sceneDepth;
float viewDepth(ivec2 pixel) {
    float raw = texelFetch(sceneDepth,pixel,0).x;
    return f.depth.y/min(raw-f.depth.x,-1.e-7);
}
float clearance(vec4 c) {
    if (c.w<=f.depth.z) return -1.0;
    vec2 uv=.5+c.xy/c.w*vec2(.5,-.5);
    ivec2 pixel=ivec2(f.viewport.xy+uv*f.viewport.zw);
    if (any(lessThan(pixel,ivec2(0))) || any(greaterThanEqual(pixel,textureSize(sceneDepth,0))))
        return 0.0;
    return viewDepth(pixel)-c.w;
}
vec3 surfaceDelta(vec2 ndc, vec2 stepUV, float z, float z1) {
    vec2 uv = (ndc-vec2(f.eye.w,f.forward.w))/vec2(f.right.w,f.up.w);
    vec2 delta = uv*(z1-z)+z1*stepUV/vec2(f.right.w,f.up.w);
    return f.forward.xyz*(z1-z)+f.right.xyz*delta.x+f.up.xyz*delta.y;
}
// Reconstruct only close hits from the scene Z buffer. Reject occluded
// flakes well behind a surface, silhouettes and faces moving away from us.
bool sceneHit(vec3 start, vec3 p, out vec2 normal, out float gap, out bool floorHit) {
    floorHit=false;
    vec4 c = projectPoint(p);
    if (c.w <= f.depth.z || c.w >= f.depth.w) return false;
    vec2 ndc = c.xy/c.w;
    if (any(greaterThan(abs(ndc),vec2(.993)))) return false;
    ivec2 pixel = ivec2(f.viewport.xy + (.5+ndc*vec2(.5,-.5))*f.viewport.zw);
    ivec2 dim = textureSize(sceneDepth,0);
    if (any(lessThan(pixel,ivec2(2))) || any(greaterThanEqual(pixel,dim-2))) return false;
    float z = viewDepth(pixel);
    float d = z-c.w;
    if (d < -(length(p-start)*2.6+4.0) || d > 38.0 || z>=f.depth.w*.997) return false;
    ivec2 ix = ivec2(2,0), iy = ivec2(0,2);
    float x1=viewDepth(pixel+ix), x0=viewDepth(pixel-ix);
    float y1=viewDepth(pixel+iy), y0=viewDepth(pixel-iy);
    float sx=abs(x1-z)<abs(x0-z) ? 1.0 : -1.0;
    float sy=abs(y1-z)<abs(y0-z) ? 1.0 : -1.0;
    float zx=sx>0.0?x1:x0, zy=sy>0.0?y1:y0;
    if (max(abs(zx-z),abs(zy-z)) > max(24.0,z*.05)) return false;
    vec3 tx = surfaceDelta(ndc,vec2(4.0*sx/f.viewport.z,0),z,zx);
    vec3 ty = surfaceDelta(ndc,vec2(0,-4.0*sy/f.viewport.w),z,zy);
    vec3 n = cross(tx,ty);
    if (dot(n,n)<1.e-12) return false;
    n = normalize(n);
    vec3 ray = (p-f.eye.xyz)/c.w;
    if (dot(n,ray)>0.0) n=-n;
    float offset = -d*dot(n,ray);
    if (offset>8.0 || offset-dot(p-start,n)<-2.0 || dot(p-start,n)>=-.001) return false;
    floorHit = n.z>.48;
    if (floorHit) {
        gap=offset/n.z;
        normal=vec2(0);
        return offset<2.0;
    }
    if (n.z<-.48) return false;
    normal=normalize(n.xy);
    gap=offset/length(n.xy);
    return true;
}
// Project the point ON the face, not the flake in front of it. A positive
// gap means we can see past the lip. Offscreen/occluded is unknown, never
// evidence for extending a face beyond its last confirmed contact.
int supportAt(vec3 point, vec2 n) {
    vec4 c=projectPoint(point);
    if (c.w<=f.depth.z || c.w>=f.depth.w || any(greaterThan(abs(c.xy),vec2(.995*c.w)))) return -1;
    float delta=clearance(c);
    float incidence=clamp(abs(dot((point.xy-f.eye.xy)/c.w,n)),.18,1.0);
    float tolerance=clamp(2.1*c.w/(f.viewport.w*abs(f.up.w)),2.0,8.0);
    if (abs(delta)*incidence<=tolerance) return 1;
    return delta>0.0 ? 0 : -1;
}
#endif
bool patchHit(vec2 center, vec3 start, vec3 p, out vec2 n, out float gap, out vec4 limits) {
    int i=wallAt(center);
    if (i<0) return false;
    vec4 w=f.walls[i];
    n=w.zw;
    float before=dot(start.xy-w.xy,n);
    gap=dot(p.xy-w.xy,n);
    if (before< -2.0 || gap>8.0 || gap>=before-.001) return false;
    // Test at the crossing as well as the endpoint. A fast flake may fly
    // over the lip or around the corner in a single step.
    vec3 crossing=mix(start,p,clamp(before/(before-gap),0.0,1.0));
    vec2 t=vec2(-n.y,n.x);
    vec4 span=wallRange(i);
    float u=dot(crossing.xy-w.xy,t), v=dot(p.xy-w.xy,t);
    if (min(p.z,crossing.z)<span.x || max(p.z,crossing.z)>=span.y ||
        min(u,v)<span.z || max(u,v)>span.w) return false;
#ifdef DEPTH_CONTACTS
    if (supportAt(p-vec3(n*gap,0),n)==0) return false;
#endif
    limits=vec4(span.y,span.zw+dot(w.xy,t),1.0);
    return true;
}
void beginEddy(inout Flake q, vec2 n, float gap, float base, vec4 limits) {
    float offset=dot(q.pos.xy,n)-gap;
    q.plane=vec4(n,offset,.001);
    q.aux.x=min(base,q.pos.z-3.0);
    q.aux.y=0.0;
    if (limits.w==0.0) {
        // A depth-only contact gets a short, renewable footprint. It cannot
        // turn into a persistent invisible wall if the camera turns away.
        float u=dot(q.pos.xy,vec2(-n.y,n.x));
        limits=vec4(q.pos.z+6.0,u-9.0,u+9.0,2.0);
    }
    q.bounds=limits;
    q.pos.xy+=n*max(0.0,3.5+5.0*q.aux.z-gap);
    q.vel.xy=(q.vel.xy-n*dot(n,q.vel.xy))*.24+n*(9.0+14.0*q.aux.w);
    q.vel.z=16.0+22.0*q.aux.w;
    q.pos.w=max(q.pos.w,.6);
}
void releaseEdge(inout Flake q, bool over) {
    // Carry this particle through the turn. Leave the normal and offset in
    // place briefly to avoid re-catching it on the same coarse sample.
    q.plane.w=0.0;
    q.aux.y=0.0;
    q.bounds.w=-.37-.19*q.aux.z;
    q.pos.w=max(q.pos.w,1.0+.7*q.aux.w);
    if (over) q.vel.z=max(q.vel.z,18.0+14.0*q.aux.w);
}
// A cache cell ending halfway along a building is not an exposed corner.
// Continue only if a nearby probe confirms this height on the same plane.
bool joinFace(inout Flake q, vec2 foot, vec2 center) {
    int i=wallAt(center);
    if (i<0) return false;
    vec4 face=f.walls[i];
    if (dot(face.zw,q.plane.xy)<.97 || abs(dot(foot-face.xy,face.zw))>5.0) return false;
    vec4 span=wallRange(i);
    vec2 t=vec2(-q.plane.y,q.plane.x);
    float u=dot(foot-face.xy,t);
    if (q.pos.z<span.x || q.pos.z>=span.y || u<span.z || u>span.w) return false;
    q.bounds=vec4(span.y,span.zw+dot(face.xy,t),1.0);
    q.aux.x=span.x;
    return true;
}
void eddy(inout Flake q, vec3 flow, float dt) {
    vec2 n=q.plane.xy;
    vec2 tangent=vec2(-n.y,n.x);
    float elapsed=q.plane.w;
    float phase=tau*q.aux.w;
    float speed=f.amount.x;
    float gap=dot(q.pos.xy,n)-q.plane.z;
    bool measured=q.bounds.w==1.0;
    float lip=measured ? 1.0-smoothstep(36.0,110.0,q.bounds.x-q.pos.z) : 0.0;
#ifdef DEPTH_CONTACTS
    vec3 foot=q.pos.xyz-vec3(n*gap,0);
    int support=supportAt(foot,n);
    if (support==0) {
        releaseEdge(q,q.vel.z>0.0);
        return;
    }
    if (support>0 && supportAt(foot+vec3(0,0,70),n)==0) lip=1.0;
#endif
    // Taller faces keep the slower wall clock. Near a lip the normal
    // circulation gives way to a small updraft, even with long wall times.
    float turn=q.vel.w*(1.83+.75*q.aux.z)+phase;
    float spread=10.0+27.0*q.aux.z;
    float target=5.0+spread*(.84+.48*sin(turn*.83)+.17*sin(turn*1.74));
    target=mix(target,6.0+6.0*q.aux.z,lip);
    float drift=clamp(dot(tangent,flow.xy)*.26,-72.0,72.0)*speed;
    vec2 v=tangent*(drift+(47.0-23.0*lip)*cos(turn))+n*clamp((target-gap)*4.8,-64.0,64.0);
    float lift=(55.0*exp(-elapsed*2.1)-24.0*elapsed)*speed+43.0*sin(turn);
    lift=mix(lift,24.0+15.0*q.aux.w+9.0*sin(turn),lip);
    q.vel.xyz=mix(q.vel.xyz,vec3(v,lift),1.0-exp(-dt*14.0));
    q.pos.xyz+=dt*q.vel.xyz;
    gap=dot(q.pos.xy,n)-q.plane.z;
    q.pos.xy+=n*max(0.0,3.0-gap);
    q.plane.w+=dt*speed;
    q.pos.w=max(.0,1.25+1.15*q.aux.w-q.plane.w);
    if (q.pos.z<=q.aux.x+1.0) {
        q.pos.w=0.0;
        q.plane=vec4(0);
        return;
    }
    float u=dot(q.pos.xy,tangent);
    bool beyond=u<q.bounds.y || u>q.bounds.z;
    bool above=q.pos.z>=q.bounds.x;
    vec3 nextFoot=q.pos.xyz-vec3(n*max(gap,3.0),0);
#ifdef DEPTH_CONTACTS
    // Check the new position immediately, including during a long 4x swirl.
    // Only a visible surface can extend a depth contact around the camera.
    int next=supportAt(nextFoot,n);
    if (next==0) {
        releaseEdge(q,lip>.5 && q.vel.z>0.0);
        return;
    }
    if (next>0 && !measured) {
        q.bounds.xyz=vec3(q.pos.z+6.0,u-9.0,u+9.0);
        return;
    }
    if (next>0 && !above && beyond) {
        q.bounds.yz=vec2(u-9.0,u+9.0);
        return;
    }
#endif
    if (!measured || (beyond && !above)) {
        vec2 dir=normalize(f.wind.xy);
        if (joinFace(q,nextFoot.xy,nextFoot.xy-dir*44.0) ||
            joinFace(q,nextFoot.xy,nextFoot.xy-dir*124.0)) return;
    }
    if (above || beyond) releaseEdge(q,above);
}
)snow";

static const char kSnowStep[] = R"snow(
void main() {
    uint id=gl_GlobalInvocationID.x;
    if (id>=f.stepId.y) return;
    uint seed=mixBits(id+953u);
    float type=hash(seed+2u);
    bool air=type<.73, powder=type>.955;
    float density=air ? f.amount.z : f.amount.w;
    float dt=f.anchor.w;
    float reach=max(f.radius.x,f.radius.y);
    // Reserve a fraction of IDs for nearby air. Increasing the outer radius
    // cannot spread every flake out of the player's street.
    float band=hash(seed+11u);
    float home=min(reach,band<.014?768.0:band<.038?1536.0:band<.094?3072.0:6144.0);
    // Stable IDs preserve trajectories across camera movement, quality
    // changes and budget adjustments. Newly admitted IDs initialize in place.
    bool fresh=id>=f.stepId.z;
    Flake q;
    vec2 xy=vec2(0);
    if (!fresh) {
        q=particles[id];
        xy=q.pos.xy-f.anchor.xy;
        fresh=q.pos.w<=0.0 || dot(xy,xy)>home*home || q.pos.z>f.anchor.z+f.radius.w+4096.0;
    }
    if (fresh) {
        uint h=mixBits(seed^mixBits(f.stepId.x));
        float az=tau*hash(h+1u);
        xy=vec2(cos(az),sin(az))*(home*sqrt(hash(h+3u)));
        q.pos.xy=f.anchor.xy+xy;
        q.plane=vec4(0);
        q.bounds=vec4(0);
        q.aux=vec4(0,0,hash(h+7u),hash(h+9u));
        q.vel.w=id>=f.stepId.z ? .4 : 0.0;
        q.pos.w=2.6+hash(h+5u)*3.6;
    }
    float range=length(xy);
    int l=levelAt(range);
    float base=groundAt(l,q.pos.xy);
    bool detailed=range<=f.radius.y;
    bool collisions=detailed && range<=f.radius.z;
    if (fresh) {
        float altitude=air ? mix(.045,.995,hash(seed+f.stepId.x))*f.radius.w : (powder?12.0:2.0)+(powder?33.0:14.0)*q.aux.w;
        q.pos.z=base+altitude;
        q.aux.x=base;
        q.vel.xyz=vec3(f.wind.xy*(air?.85:.38),air ? -53.0 : 0.0);
    }
    // The nearest height can jump to a ledge or roof before the actual
    // face. Keep street elevation only until we reach or clear it.
    if (q.plane.w>0.0) {
        base=q.aux.x;
    } else {
        if (collisions && l==0 && base>q.aux.x+36.0 && base>q.pos.z && q.aux.y<.85) {
            base=q.aux.x;
            q.aux.y+=dt;
        } else {
            q.aux.x=base;
            q.aux.y=0.0;
        }
    }
    float h=q.pos.z-base;
    vec4 current=detailed ? flowAt(l,q.pos.xy,h) : vec4(f.wind.xy,-8.0,0);
    ivec2 ij=clamp(ivec2(floor((q.pos.xy-f.grid[l].xy)/f.grid[l].z+.5)),ivec2(0),ivec2(23));
    int patchId=patchIndex(l,ivec2(round(f.grid[l].xy/f.grid[l].z))+ij);
    float supply=patches[patchId].loose;
    if (!air && dt>0.0) atomicAdd(patches[patchId].moving,1u);
    vec3 flow=current.xyz;
    float s=q.aux.z;
    float phase=q.aux.w*tau;
    float time=f.clockTime.x;
    q.vel.w+=dt;
    if (q.plane.w>0.0 && collisions) {
        eddy(q,flow,dt);
    } else {
        if (q.plane.w>0.0) releaseEdge(q,false);
        float released=smoothstep(0.0,.29,-q.bounds.w);
        if (q.bounds.w<0.0) q.bounds.w=min(0.0,q.bounds.w+dt);
        q.pos.w-=dt;
        vec3 start=q.pos.xyz;
        float lift=length(flow.xy)*.056*(.36+.64*supply);
        flow.z-=air ? 42.0+51.0*s : (powder ? 9.0 : 29.0);
        if (detailed) {
            // Different drag and flutter keep a moving gust from sweeping
            // every flake into exactly the same line at high wind settings.
            flow.xy*=1.13-.26*s;
            flow.xy+=vec2(sin(phase+3.6*time),cos(1.5*phase+4.2*time))*14.5*f.wind.z;
            flow.z+=14.0*sin(phase+time*6.2)*f.wind.z;
            if (!air) {
                flow.z+=lift*(1.0-smoothstep(5.0,48.0,h));
                flow.z-=max(h-(powder?37.0:24.0),0.0)*1.75;
            }
        }
        // The near-ground field is still sheltered on the upwind side.
        // Blend into the moving gust across the lip before settling again.
        if (released>0.0) {
            flow.xy=mix(flow.xy,f.wind.xy,.68*released);
            flow.z=mix(flow.z,14.0+12.0*sin(phase),released);
        }
        q.vel.xyz=mix(q.vel.xyz,flow,1.0-exp(-dt*(air?4.8:8.2)));
        q.pos.xyz+=q.vel.xyz*dt;
        vec2 n;
        float gap;
        bool contact=false, floorHit=false;
        if (collisions && dt>0.0) {
            vec4 limits=vec4(0);
#ifdef DEPTH_CONTACTS
            contact=sceneHit(start,q.pos.xyz,n,gap,floorHit);
            if (contact) atomicAdd(depthHits,1u);
#endif
            if (!contact && l==0) {
                floorHit=false;
                contact=patchHit(start.xy,start,q.pos.xyz,n,gap,limits);
                if (!contact) contact=patchHit(start.xy-normalize(f.wind.xy)*76.0,start,q.pos.xyz,n,gap,limits);
            }
            if (contact) {
                if (floorHit) {
                    base=q.pos.z-gap;
                } else if (released==0.0 || dot(n,q.plane.xy)<.95 ||
                           abs(dot(q.pos.xy,q.plane.xy)-q.plane.z-gap)>10.0) {
                    beginEddy(q,n,gap,base,limits);
                }
            }
        }
        if (q.plane.w==0.0) {
            if (q.pos.z<base-18.0 || q.pos.z>base+f.radius.w+42.0) {
                q.pos.w=0.0;
            } else if (q.pos.z<base+2.0 && !(released>0.0 && q.vel.z>0.0 && q.pos.z>=base-1.0)) {
                // Entrained grains skip and settle. Recycle airborne snow.
                // A rising flake rounding the lip is still inside this
                // two-unit landing tolerance for a few high-FPS frames.
                if (air) {
                    q.pos.w=0.0;
                    if (dt>0.0 && density>0.0) atomicAdd(patches[patchId].settled,1u);
                }
                else {
                    q.pos.z=base+2.0;
                    q.vel.z=max(5.0,lift*(.6+s));
                    q.vel.xy*=.86;
                }
            } else if (q.pos.z>base+f.radius.w) {
                q.pos.z=base+f.radius.w;
                q.vel.z=-abs(q.vel.z)*.4;
            }
        }
    }
    particles[id]=q;
    if (q.plane.w>0.0) atomicAdd(held,1u);
    if (density<=0.0 || q.pos.w<=0.0 || range>f.radius.x) return;
    vec4 clip=projectPoint(q.pos.xyz);
    if (clip.w<=f.depth.z || clip.w>=f.depth.w || any(greaterThan(abs(clip.xy),vec2(1.05*clip.w)))) return;
    float fade=smoothstep(23.0,90.0,clip.w) * (1.0-smoothstep(.84,1.0,range/f.radius.x));
    fade*=1.0-smoothstep(.82,1.0,range/home);
    // Keep subpixel grains visible without turning a distant hillside into a
    // luminous band. Occlusion also keeps hidden sprites out of the draw list.
    float haze=range/1350.0;
    fade/=1.0+haze*haze;
#ifdef DEPTH_CONTACTS
    float gapToScene=clearance(clip);
    if (gapToScene < -max(1.5,clip.w*.0015)) return;
    if (powder) fade*=smoothstep(-2.0,31.0,gapToScene);
#endif
    fade*=smoothstep(.0,.21,q.vel.w)*smoothstep(0.0,.24,q.pos.w);
    if (q.plane.w==0.0) {
        fade*=1.0-smoothstep(.86,1.02,(q.pos.z-base)/f.radius.w);
        if (air) fade*=max(smoothstep(0.0,17.0,q.pos.z-base),smoothstep(0.0,.29,-q.bounds.w));
        else fade*=1.0-.86*current.w;
    } else fade*=.76*sqrt(f.amount.x*2.0);
    if (!air) {
        if (node(l,ij)<-1.e10) return;
        float entrainment=smoothstep(40.0,265.0,length(current.xy));
        fade*=patches[patchId].opacity * supply * (.24+.76*entrainment);
    }
    // Reduce overdraw for a short simulation radius, retaining nearby flakes
    // with identical trajectories when only the visibility slider changes.
    float spacing=clamp(reach/6144.0,.125,1.0);
    if (hash(seed+19u)>min(1.0,spacing*spacing*1.9)) return;
    float alpha=fade*f.wind.w*density;
    if (alpha<.005) return;
    vec2 pixelNdc=2.0/f.viewport.zw;
    float px=.5*f.viewport.w*f.up.w/clip.w;
    bool path=f.amount.y>.5 && !powder && hash(seed+23u)<(q.plane.w>0.0?.24:.092);
    vec2 axis=vec2(0,1);
    float width=0.0, extent=0.0;
    vec3 color;
    if (path) {
        vec4 tail=projectPoint(q.pos.xyz-q.vel.xyz*(q.plane.w>0.0?.112:.059));
        vec2 trail=(clip.xy/clip.w-tail.xy/max(f.depth.z,tail.w))/pixelNdc;
        float len=length(trail);
        if (len>.05) axis=trail/len;
        width=clamp(2.5*px,1.27,7.0);
        extent=width+clamp(.5*len,0.0,46.0);
        clip.xy-=axis*(extent-width)*pixelNdc*clip.w;
        float speed=length(q.vel.xyz);
        color=speed>490.0?vec3(1.0,.695,.30):speed>245.0?vec3(.14,.79,.99):vec3(.12,.48,.96);
        alpha=-min(.96,alpha*.88);
    } else if (powder) {
        width=clamp((22.0+33.0*s)*px,2.0,165.0);
        extent=width*1.45;
        axis=vec2(cos(phase),sin(phase));
        color=vec3(.62,.72,.85);
        alpha=min(.15,alpha*.049);
    } else {
        float size=air ? (1.15+1.34*s) : (.86+1.1*s);
        width=clamp(size*px,1.05,8.5);
        extent=width;
        color=vec3(.73,.83,.95);
        alpha=min(.92,alpha*(air?.67:.47)*(.65+.35*s));
    }
    if (range>768.0) atomicAdd(distant,1u);
    if (q.plane.w>0.0) atomicAdd(visibleHeld,1u);
    uint outId=atomicAdd(instances,1u);
    sprites[outId].clip=clip;
    sprites[outId].axes=vec4(vec2(-axis.y,axis.x)*width*pixelNdc,axis*extent*pixelNdc);
    sprites[outId].tint=vec4(color,alpha);
}
)snow";

static const char kSnowVertex[] = R"snow(
layout(location=0) out vec2 uv;
layout(location=1) out vec4 tint;
void main() {
    Sprite s=sprites[gl_InstanceIndex];
    uv=vec2(gl_VertexIndex&1,(gl_VertexIndex>>1)&1)*2.0-1.0;
    tint=s.tint;
    gl_Position=s.clip;
    gl_Position.xy+=(uv.x*s.axes.xy+uv.y*s.axes.zw)*s.clip.w;
}
)snow";

static const char kSnowFragment[] = R"snow(
layout(location=0) in vec2 uv;
layout(location=1) in vec4 tint;
layout(location=0) out vec4 result;
void main() {
    float opacity;
    if (tint.a<0.0) {
        float taper=.64+.36*smoothstep(-1.0,.73,uv.y);
        float x=uv.x/taper;
        float y=max(abs(uv.y)-.59,0.0)/.41;
        opacity=(1.0-smoothstep(.0,1.0,x*x+y*y))*(.35+.65*smoothstep(-1.0,.64,uv.y));
    } else {
        float r=max(0.0,1.0-dot(uv,uv));
        opacity=r*r;
    }
    result=vec4(tint.rgb,opacity*abs(tint.a));
}
)snow";

// Runtime and offline compilation must hash exactly the same GLSL.
enum class SnowProgram
{
    Wind,
    Step,
    Depth,
    Vertex,
    Fragment
};
struct SnowSource
{
    const char* name;
    ShaderCompiler::Stage stage;
    std::string glsl;
};

static SnowSource SnowShader(SnowProgram program)
{
    using Stage = ShaderCompiler::Stage;
    const std::string head = "#version 450\n";
    switch (program)
    {
        case SnowProgram::Wind: return {"blizzard_wind", Stage::Compute, head + kSnowFrame + kSnowWind};
        case SnowProgram::Step: return {"blizzard_step", Stage::Compute, head + kSnowFrame + kSnowContact + kSnowStep};
        case SnowProgram::Depth:
            return {"blizzard_depth", Stage::Compute,
                    head + "#define DEPTH_CONTACTS\n" + kSnowFrame + kSnowContact + kSnowStep};
        case SnowProgram::Vertex:
            return {"blizzard_vs", Stage::Vertex, head + "#define SNOW_VERTEX\n" + kSnowFrame + kSnowVertex};
        default: return {"blizzard_fs", Stage::Fragment, head + kSnowFragment};
    }
}
