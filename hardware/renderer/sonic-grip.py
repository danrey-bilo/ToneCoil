"""Black 1x12, seven-and-a-quarter inch dogbone grip and round-wire brackets.

Preview from the host checkout:
  python hardware/renderer/sonic-grip.py out/sonic --samples 12 --scale 2
Production layers use --plates --scale 4 --samples 144.
Compiled pictures do not require bpy or a GPU in ToneCoil.
"""
import argparse
from math import sin, cos, pi
from pathlib import Path
import bpy
from studio_mesh import setup, camera, softbox, finish, prism, lathe, rings, cut, apply, edge, render

def ease(x):
    v=max(0,min(1,x))
    return v*v*(3-2*v)

def crown(x):
    # The relaxed bridge has a shallow dip. A perfectly straight top reads
    # like a rigid bar. The end pads both make contact with the same deck.
    t=abs(x)/83.44
    return 20.25+(1.-t*t)**2*(.49*sin(.078*x-.42)-.09*cos(.042*x))-3.10*t**3.8

def arch(x):
    v=abs(x)
    return (crown(x)-9.38-.12*cos(x*.075))*(1-ease((v-52)/24))**1.18

def outline():
    xs=[-83.44+166.88*i/192 for i in range(193)]
    def nose(t):
        return [(t*(83.44+8.64*sin(i*pi/64)),8.575+8.575*cos(i*pi/64))
                for i in range(1,64)]
    return [(x,crown(x)) for x in xs]+nose(1)+[(x,arch(x)) for x in reversed(xs)]+nose(-1)[::-1]

def racetrack(x,z,w,h):
    return [(x+s*(w-h)*.5+h*.5*cos(a),z+h*.5*sin(a))
        for s in (1,-1) for i in range(49) for a in ((i/48-s*.5)*pi,)]

def grip():
    obj=prism('Rubber · moulded grip',outline(),-12.20,12.20,rubber,'y')
    # Two real through-slots. Front walls and slot entrances have different radii.
    apply(edge(obj,1.86,12,angle=.32,clamp=False))
    for sign in (-1,1):
        cutter=prism('Slot',racetrack(sign*76.65,8.00,19.48,6.65),-14.,14.,axis='y')
        cut(obj,cutter)
    apply(edge(obj,.54,8,angle=.42,clamp=False))
    # Shallow transverse moulding at each shoulder, stopping at the edge roll.
    for sign in (-1,1):
        for j in range(7):
            x=sign*(29.+6.2*j)
            low=x-1.6
            high=x+1.6
            cut(obj,prism('Recess',[(low,crown(low)-.29),(high,crown(high)-.29),
                 (high+.17,24.),(low-.17,24.)],-12.45,12.45,axis='y'))
    return edge(obj,.044,3,angle=.46,clamp=False)

def wire(x):
    # A bent, continuous bar through the slot. Elliptical sections descend
    # into the forged flat ends. Tangency at both bends is continuous.
    sections=[]
    for i in range(28):
        t=i/27
        a=t*pi*.5
        sections.append((13.94+5.08*sin(a),2.95+5.08*cos(a),a,2.24,2.24))
    sections.extend([(19.04,2.58,1.64,2.44,2.26),(19.32,2.09,1.81,2.67,2.16),
                     (19.87,1.75,2.22,2.95,1.8),(20.51,1.37,2.58,3.39,1.36),
                     (21.71,1.22,3.06,3.6,1.16),(22.58,1.22,pi,3.54,1.06)])
    allsec=[(-y,z,-a,w,h) for y,z,a,w,h in reversed(sections)]+sections
    n=64
    return rings('Nickel · bent staple',[(x+w*cos(u),y+h*sin(u)*sin(a),z+h*sin(u)*cos(a))
           for y,z,a,w,h in allsec for j in range(n) for u in (j*2*pi/n,)],n,nickel)

def tab(x,sign):
    # Rolled nose, chamfered ears, real counterbore for the retaining screw.
    path=[(0,18.3),(2.3,18.65),(3.27,19.7),(4.33,22.64),(4.64,24.38),
          (4.39,26.49),(3.98,28.28),(3.68,28.76),(3.06,29.03),(-3.06,29.03),
          (-3.68,28.76),(-3.98,28.28),(-4.39,26.49),(-4.64,24.38),
          (-4.33,22.64),(-3.27,19.7),(-2.3,18.65)]
    obj=prism('Foot · flat return',[(x+i,sign*y) for i,y in path],.015,1.58,forged)
    cut(obj,lathe('Countersink',(x,sign*24.13,0),[(2.24,-1.),(2.24,.04),(3.91,1.665),(3.91,3.4)]))
    return edge(obj,.19,6,clamp=False)

def bolt(x,sign):
    # The nickel Phillips oval has its own screw-drive orientation.
    y=sign*24.13
    # End the screw at the lid plane. A full thread would project below the
    # foot in the isolated RGBA plate, outside the opaque part of the grip.
    obj=lathe('M4 · retaining screw',(x,y,-.68),
         [(2.126,.70),(3.53,2.13),(3.55,2.35),(3.51,2.61),
          (3.31,2.82),(2.75,3.16),(2.25,3.33),(1.5,3.52),(.72,3.6)],silver)
    a=.29 if x<0 else -.95
    points=[(1.95,.392),(.78,.392),(.49,.53),(.393,.78),(.393,1.95)]
    xy=[]
    for k in range(4):
        t=a+k*.5*pi
        xy.extend([(u*cos(t)-v*sin(t),u*sin(t)+v*cos(t)) for u,v in points])
    cut(obj,rings("Cross drive",[(x+dx*q,y+dy*q,h-.68) for h,q in ((1.24,.42),(3.85,1.05))
        for dx,dy in xy],len(xy),None))
    return edge(obj,.045,4,clamp=False)

def studio():
    camera(212.0,1600.,6.10,10.05)
    softbox("Window left",(-126,-115,206),(183,135),628000.,(1.,.959,.913))
    softbox("Skylight",(67,68,158),(255,67),373000.,(.77,.85,1.))
    softbox("Vertical right",(185,-35,68),(36,171),154000.,(1.,.962,.891))
    softbox("Camera strip",(-44,-226,72),(32,187),45000.,(.99,.932,.835))
    softbox("White bounce",(-5,-172,21),(210,56),40050.,(.94,.96,.985))
    softbox("Edge line",(70,-81,121),(16,28),48000.,(1.,.945,.851))
    softbox("Front edge",(-44,-244,22),(112,32),117400.,(1.,.965,.893))
    softbox("Entrance edge",(25,-306,27),(24,75),78230.,(1.,.951,.86))
    softbox("Edge on top",(-8,72,76),(64,20),13700.,(.95,.968,1.))
    deck=prism('Cabinet lid',[(-430,-290),(430,-290),(430,210),(-430,210)],-5.,0.,
              finish('Vinyl',(.041,.038,.036),.57),axis='z')
    deck.visible_camera=False
    return deck

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('folder',type=Path)
    parser.add_argument('--samples',type=int,default=10)
    parser.add_argument('--scale',type=int,default=2)
    parser.add_argument('--plates',action='store_true')
    parser.add_argument('--save',action='store_true')
    args=parser.parse_args()
    args.folder.mkdir(exist_ok=True,parents=True)
    s=setup(400*args.scale,68*args.scale,args.samples)
    rubber=finish('Black · vulcanised rubber',(.0096,.0099,.0113),.439,0,.41,grain=(.223,.012,.059))
    nickel=finish('Cast nickel',(.739,.68,.592),.176,.98,grain=(.16,.0015,.041))
    forged=finish('Stamped nickel',(.68,.611,.505),.225,.96,grain=(.13,.0045,.056))
    silver=finish('Polished head',(.88,.841,.785),.115,.99,grain=(.138,.002,.025))
    deck=studio()
    strap=grip()
    brackets=[wire(x) for x in (-76.2,76.2)]
    brackets.extend(tab(x,sign) for x in (-76.2,76.2) for sign in (-1,1))
    fasteners=[bolt(x,sign) for x in (-76.2,76.2) for sign in (-1,1)]
    if args.save:
        bpy.ops.wm.save_as_mainfile(filepath=str((args.folder/'Fender-Super-Sonic-60.blend').resolve()))
    render(args.folder/'assembly.png')
    if args.plates:
        for name in ('strap','buckle','heads','contact'):
            shadow=name=='contact'
            deck.visible_camera=shadow
            deck.is_shadow_catcher=shadow
            strap.is_holdout=name in ('buckle','heads')
            strap.visible_camera=not shadow
            for obj in brackets:
                obj.visible_camera=name in ('buckle','heads')
                obj.is_holdout=name=='heads'
            for obj in fasteners:
                obj.visible_camera=name=='heads'
            render(args.folder/(name+'.png'))
