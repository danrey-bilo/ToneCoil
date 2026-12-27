"""Boss compact pedal. Full scale side and toe hardware, rendered offline.

Studio setup, millimetres. Run with the same bpy installation as sonic-grip.py.
From ToneCoil: python hardware/renderer/compact-fittings.py out/fittings
For the yellow chassis add --model od-1 and for the orange one --model ds-1.
For production add --samples 144 --scale 3 --plates --save
See compact-fittings.cjs for plate separation and registration.
"""
from pathlib import Path
import argparse
from math import sin, cos, pi, radians
import bpy
from studio_mesh import setup, camera, finish, softbox, render, lathe, rings, cut, prism, edge

PITCH=14.0
D=589.
STEPS=160
def fixture():
    # Long white ceiling, a window over the player's left shoulder and
    # a narrower, cooler strip behind. Do not copy/mirror left to right.
    softbox("Window",(-114,-49,165),(93,148),335000.,(1.,.945,.851),(0,0,0))
    softbox("Strip",(-43,126,70),(166,32),214000.,(.873,.919,1.),(0,0,0))
    softbox("Right window",(144,-14,116),(55,171),221000.,(1.,.956,.912),(21,0,0))
    softbox("Bounce",(-36,-145,33),(104,96),99140.,(.866,.907,.986),(0,0,-8))
    softbox("Soffit",(52,-103,102),(59,12),27900.,(.944,.965,1.),(0,-20,-6))
    softbox("Tall card",(-194,65,21),(65,150),97600.,(.946,.97,1.),(0,0,0))
    softbox("Low reflector",(137,30,-84),(94,66),118000.,(.885,.913,1.),(0,0,-10))
    softbox("Rear card",(-78,110,-32),(77,43),86900.,(1.,.86,.728),(0,0,-10))
    softbox("Toe reflection",(-29,-167,-27),(65,43),242615.,(.96,.918,.85),(0,-78,0))
    softbox("Cool edge",(33,52,124),(49,60),35640.,(.84,.924,1.),(0,0,0))
    if orange:
        softbox("Cool card at the tip",(-6.1,-91.5,-29.4),(8.3,18.3),146.,(.814,.911,1.),(0,-78,0))
    # Occluders remain in the world for reflections and indirect light.
    bed=edge(prism("Floor · dark cloth",[(-410,-400),(420,-400),(420,400),(-410,400)],-46,-42,
         finish("Cloth",(.017,.018,.02),.81)),.4)
    bed.visible_camera=False

def square(name,center,extent,r,material):
    x,y,z=center
    X,Y,Z=[a*.5 for a in extent]
    obj=edge(prism(name,[(x-X,y-Y),(x+X,y-Y),(x+X,y+Y),(x-X,y+Y)],z-Z,z+Z,material),r,6)
    obj.visible_camera=False
    return obj

def circular(profile,n=STEPS,spin=0):
    return [(r*cos(2*pi*i/n+spin),r*sin(2*pi*i/n+spin),d) for r,d in profile for i in range(n)]

def orient(obj,sign,where):
    obj.rotation_euler[1]=.5*pi*sign
    obj.location=where
    return obj

def make_pin(sign):
    xyz=(sign*(33.404 if orange else 33.16),0,0)
    washer=rings("Thin bearing washer",circular([
        (1.74,-.30),(3.10,-.30),(3.22,-.24),(3.25,.04),(3.22,.13),
        (3.17,.179),(3.10,.202),(1.74,.206)]),STEPS,washer_mat,closed=True)
    mid=rings("Nylon bush",circular([
        (1.61,.15),(2.935,.15),(2.998,.221),(3.0,.41),(2.963,.50),(1.61,.51)]),STEPS,nylon,closed=True)
    pivot=lathe("Shoulder screw",(0,0,0),[
        (1.47,-1.24),(1.62,-1.19),(1.63,.425),(2.744,.438),(2.913,.49),(3.016,.587),
        (3.023,.681),(3.023,1.103),(2.986,1.243),(2.929,1.359),(2.817,1.498),
        (2.647,1.64),(2.46,1.726),(2.09,1.868),(1.69,1.99),(.91,2.142),(.316,2.18)],oxide)
    # A shallow cruciform recess cuts through the true crown.
    cutout=[]
    for i in range(4):
        a=i*pi/2+(.53 if sign<0 else -.28)
        for u,v in [(1.74,.282),(.555,.304),(.384,.39),(.296,.566),(.282,1.74)]:
            cutout.append((u*cos(a)-v*sin(a),u*sin(a)+v*cos(a)))
    cut(pivot,rings("Punch",[(x*q,y*q,h) for h,q in ((.79,.42),(2.45,1.05))
        for x,y in cutout],len(cutout),None))
    edge(pivot,.033,4,angle=.32,clamp=False)
    return [orient(o,sign,xyz) for o in (washer,mid,pivot)]

def make_jack(sign):
    xyz=(sign*32.84,-(2.94 if sign<0 else 3.537),-14.65)
    a=-.506 if sign<0 else .04
    if orange:
        # The DS-1 shows a 2 mm nut below a narrow pivot. The shoulders of
        # the two sockets are level even though the nuts have different flats.
        xyz=(sign*33.018,-(1.953 if sign<0 else 1.53),-14.65)
        a=.31 if sign<0 else -.183
    # Rolled washer, hexagonal nut, thread and turned lip share the same axis.
    washer=rings("Rolled washer",circular([
        (4.39,-.54),(6.66,-.54),(6.71,-.43),(6.71,.1),(6.665,.148),(4.39,.148)]),
        STEPS,nickel,closed=True)
    nut=lathe("Turned hex nut",(0,0,0),[(5.93,.122),(6.944,.45),(6.944,2.553),
        (6.18,2.963),(5.87,3.015),(4.55,3.015),(4.42,2.932)],cast)
    cut(nut,rings("Flats",circular([(6.92,-.1),(6.92,3.52)],6,a),6,None),'INTERSECT')
    cut(nut,lathe("Bore",(0,0,0),[(4.443,-.1),(4.443,3.68)]))
    for face in nut.data.polygons:
        face.material_index=0
        face.use_smooth=abs(face.normal.z)>.1
    edge(nut,.052,5,angle=.28,clamp=False)
    thread=[]
    turns=2
    for j in range(turns*12+1):
        for i in range(STEPS):
            t=i/STEPS
            u=j/12.
            phase=(u-t)%1
            r=4.365+.242*min(1.,max(0.,2.7*(.44-abs(phase-.5))))
            thread.append((r*cos(2*pi*t),r*sin(2*pi*t),2.715+u*.635))
    pts=[(3.43*cos(i*2*pi/STEPS),3.43*sin(i*2*pi/STEPS),2.715) for i in range(STEPS)]
    pts+=thread+circular([(4.437,4.03),(4.404,4.166),(4.36,4.305),
        (4.154,4.419),(3.57,4.419),(3.373,4.37),(3.281,4.211),(3.28,4.19),(3.28,3.05)])
    collar=rings("Thread · 40 tpi",pts,STEPS,polished,closed=True)
    sleeve=lathe("Phone socket insulator",(0,0,0),[(3.29,-.21),(3.29,1.911)],nylon)
    if orange:
        # Retain the bevels, the rolled thread and its 0.635 mm pitch. Only
        # shorten the parallel flats between the two chamfers (2.9 to 2 mm).
        for v in nut.data.vertices:
            if v.co.z>2.:
                v.co.z-=.876
        nut.data.update()
        for v in collar.data.vertices:
            v.co.z-=.876
        collar.data.update()
    return [orient(o,sign,xyz) for o in (washer,nut,collar,sleeve)]

def toe(item,d=0):
    item.rotation_euler[0]=pi*.5
    item.location=(0,-d,0)
    return item

def guide():
    # A soft, oval guide is fixed to the front wall of the moving tread.
    n=160
    points=[]
    for r,d in ((1.799,-.38),(3.77,-.38),(3.876,-.328),(3.976,-.211),
                (4.,-.118),(4.,.027),(3.952,.153),(3.845,.203),(3.72,.225),
                (2.15,.225),(1.98,.162),(1.84,.041),(1.799,-.071)):
        for i in range(n):
            t=i*2*pi/n
            width=r*.879 if orange and r<2.2 else r
            points.append((width*cos(t),r*sin(t)+1.85*(1 if i<n/2 else -1),d))
    parts=[toe(rings("Guide bush",points,n,neoprene,closed=True),.805)]
    if orange:
        # The slot in the orange front wall is an opening onto the inside of
        # the enclosure. Its dark well moves with the guide behind the stem.
        well=finish('Recess behind guide',(.0027,.0019,.0021),.816)
        back=[(2.42*cos(2*pi*i/n),2.36*sin(2*pi*i/n)+1.85*(1 if i<n/2 else -1),depth)
              for depth in (-.448,-.253) for i in range(n)]
        parts.append(toe(rings('Guide well',back,n,well),.805))
    return parts

def grip():
    shoulder=lathe("Fastener stem",(0,0,0),[
       (1.48,.924 if orange else .5),(1.49,1.204),(2.92,1.23),(3.211,1.264),(3.389,1.42),
       (3.44,1.664),(3.454,2.095)],oxide)
    ridges=42 if orange else 50
    n=ridges*12
    pts=[]
    # Draft on the tool and a fine fillet over each crest to catch the
    # window. These are straight flutes cut in the mould, not painted lines.
    for r,d,cut_depth in [
        (2.97,1.39,0),(5.15,1.39,0),(5.32,1.404,.008),(5.52,1.462,.063),
        (5.652,1.636,.161),(5.671,1.764,.212),(5.662,2.31,.221),
        (5.482,5.845,.21),(5.47,6.12,.20),(5.451,6.238,.155),
        (5.409,6.343,.09),(5.298,6.438,.021),(5.167,6.473,0),
        (5.00,6.506,0),(4.846,6.523,0),(4.734,6.52,0),(4.626,6.483,0),
        (4.565,6.477,0),(4.137,6.491,0),(2.87,6.512,0),(1.595,6.532,0),(.132,6.538,0)]:
        r*=1.-.045*min(1.,(d-1.39)/5.)
        d=d*.906+.603
        if orange and r<4.2 and d>6.36:
            d+=.182*(1.-(r/4.26)**2)
        for i in range(n):
            t=i*2*pi/n
            R=r-cut_depth*(.5+.5*cos(ridges*t))**(1.09 if orange else .81)
            if orange:
                R*=.976
            pts.append((R*cos(t),R*sin(t),d))
    knob=rings("Thumbscrew · tapered fluting",pts,n,polymer)
    # Flanks come off the waste side of the tool. A smooth gate face picks
    # up the low card. It is the same polymer, with a shallower mould grain.
    knob.data.materials.append(facing)
    for poly in knob.data.polygons:
        if poly.center.z>6.437:
            poly.material_index=1
    return [toe(shoulder),toe(knob)]

def short_jack(sign):
    # The barrel of the early OD-1 is nearly flush with the hex nut.
    # A washer projects above and below the flats when viewed from above.
    xyz=(sign*32.961,-(2.72 if sign<0 else 3.13),-14.93)
    theta=.29 if sign<0 else .432
    washer=rings("Spring washer",circular([
        (4.38,-.39),(6.57,-.39),(6.86,-.22),(6.874,.08),(6.825,.183),
        (6.716,.217),(4.38,.217)]),STEPS,nickel,closed=True)
    hexagon=lathe("Socket retainer",(0,0,0),[(5.96,.171),(6.842,.384),(6.842,1.966),
        (6.246,2.157),(5.945,2.244),(4.46,2.244),(4.37,2.17)],cast)
    cut(hexagon,rings("Flats",circular([(6.77,-.11),(6.77,2.6)],6,theta),6,None),'INTERSECT')
    cut(hexagon,lathe("Bore",(0,0,0),[(4.401,-.19),(4.401,2.74)]))
    for f in hexagon.data.polygons:
        f.material_index=0
        f.use_smooth=abs(f.normal.z)>.1
    edge(hexagon,.061,6,angle=.26,clamp=False)
    ferrule=rings("Jack lip",circular([
        (4.294,-.34),(4.332,2.445),(4.306,2.592),(4.157,2.774),
        (3.971,2.802),(3.612,2.803),(3.534,2.754),(3.276,2.628),(3.212,2.52),(3.201,-.34)]),
        STEPS,polished,closed=True)
    seat=lathe("Seat",(0,0,0),[(4.39,-.581),(4.395,.818)],nylon)
    return [orient(o,sign,xyz) for o in (washer,hexagon,ferrule,seat)]

def silver_grip():
    # Short, nickel-plated knurl with a real milled coin slot. The slot is cut
    # after turning, so its root interrupts the flutes and the bevel at both ends.
    n=36*12
    wall=finish('Rolled nickel',(.345,.34,.332),.266,.972,.488,(.107,.0048,.069))
    disk=finish('Nickel flat',(.608,.591,.558),.334,.798,.45,(.083,.005,.052))
    lip=finish('Lower rim',(.699,.665,.637),.175,.97,.45,(.129,.003,.042))
    neck=lathe("Steel shank",(0,0,0),[(1.61,.381),(1.61,1.18),(2.21,1.218),
        (3.28,1.271),(3.538,1.388),(3.69,1.504),(3.69,1.686)],nickel)
    pts=[]
    for r,d,groove in [
        (3.428,1.545,0),(3.69,1.56,0),(3.821,1.594,.028),(3.951,1.653,.116),
        (4.012,1.745,.182),(4.051,1.882,.274),(4.05,2.144,.279),(4.052,4.683,.277),
        (4.037,4.839,.222),(3.972,4.936,.174),(3.834,5.072,.061),
        (3.762,5.154,0),(3.661,5.22,0),(3.564,5.241,0),(3.445,5.262,0),
        (3.297,5.252,0),(3.125,5.214,0),(3.032,5.207,0),(2.932,5.221,0),
        (2.861,5.243,0),(2.739,5.251,0),(2.125,5.274,0),(1.13,5.295,0),(.281,5.302,0)]:
        for i in range(n):
            t=i*2*pi/n
            u=(.5+.5*cos(36*t-.1))**1.19
            rho=r-u*groove
            pts.append((rho*cos(t),rho*sin(t),d))
    cap=rings("Battery cap · coin slot",pts,n,wall)
    cap.data.materials.append(disk)
    cap.data.materials.append(lip)
    for f in cap.data.polygons:
        if f.center.z>5.202:
            f.material_index=1
        elif f.center.z>4.981 or f.center.z<1.713:
            f.material_index=2
    slot_outline=[]
    a=radians(32.4)
    for u,v in [(-0.464,-6.),(0.464,-6.),(0.464,6.),(-0.464,6.)]:
        slot_outline.append((u*cos(a)-v*sin(a),u*sin(a)+v*cos(a)))
    cut(cap,prism('Milled slot',slot_outline,4.447,5.733))
    cap.data.materials.append(finish('Slot · root',(.153,.146,.143),.451,.9,.387,(.133,.008,.062)))
    cap.data.materials.append(finish('Slot · shear',(.083,.075,.068),.541,.87,.377,(.117,.009,.057)))
    for f in cap.data.polygons:
        if f.center.z<4.446:
            continue
        p=f.center
        if abs(abs(p.x*cos(a)+p.y*sin(a))-0.464)<.0008 or abs(p.z-4.447)<.0006:
            f.material_index=3 if abs(p.z-4.447)<.0006 else 4
            f.use_smooth=False
    edge(cap,.018,4,angle=1.04,clamp=True,weighted=False)
    return [toe(neck),toe(cap)]

def still(name,region,origin,exposure=0):
    left,top,w,h=region
    s=bpy.context.scene
    s.render.resolution_x=args.scale*w
    s.render.resolution_y=args.scale*h
    cam=camera(w/PITCH,D,81.,origin[2])
    cam.location.y+=origin[1]
    cam.name=name
    cam.data.shift_x=(left+w*.5-540)/w
    cam.data.shift_y=(origin[0]-top-h*.5)/w
    s.view_settings.exposure=exposure-((1.225 if name in ["toe","thumb","bush"] else .625) if early else 0.)
    if orange and name.startswith(('left','right')):
        s.view_settings.exposure=exposure-.36
    if not args.scene_only:
        render(args.folder/(name+'.png'))
    return cam

def show(group,visible):
    for obj in group:
        obj.visible_camera=visible

if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('folder',type=Path)
    parser.add_argument('--model',choices=['metal-zone','od-1','ds-1'],default='metal-zone')
    parser.add_argument('--samples',type=int,default=10)
    parser.add_argument('--scale',type=int,default=2)
    parser.add_argument('--plates',action='store_true')
    parser.add_argument('--save',action='store_true')
    parser.add_argument('--scene-only', action='store_true',
                        help='Save the assembled model and all requested cameras without tracing the plates')
    parser.add_argument('--parts',choices=['toe','hinges','all'],default='all')
    args=parser.parse_args()
    early=args.model=='od-1'
    orange=args.model=='ds-1'
    args.folder.mkdir(exist_ok=True,parents=True)
    s=setup(128,256,args.samples)
    fixture()
    oxide=finish('Black oxide',(.065,.067,.067),.326,.81,.39,(.15,.006,.055))
    washer_mat=finish('Tempered washer',(.19,.178,.168),.386,.945,.5,(.108,.005,.056))
    nickel=finish('Pressed chrome',(.61,.59,.56),.22,.96,.5,(.111,.004,.046))
    cast=finish('Nickel nut',(.63,.589,.551),.232,.979,.48,(.128,.0091,.053))
    polished=finish('Machined chrome',(.79,.77,.71),.162,.978,.5,(.086,.002,.025))
    nylon=finish('Black nylon',(.011,.013,.012),.474,0,.346,(.124,.003,.022))
    neoprene=finish('Neoprene',(.022,.0217,.0205),.423,0,.473,(.115,.01,.067))
    polymer=finish('Moulded cap',(.0065,.0067,.0071),.488,0,.198,(.093,.005,.044))
    facing=finish('Moulded cap · gate face',(.0065,.0067,.0071),.361,0,.425,(.116,.003,.035))
    paint=finish('Graphite powder',(.056,.059,.064),.384,.23,.345,(.22,.012,.056))
    if early:
        paint=finish('Warm yellow enamel',(.85,.529,.042),.349,.15,.395,(.204,.008,.051))
        oxide=finish('Blackened steel',(.092,.091,.092),.423,.866,.386,(.138,.009,.067))
        cast=finish('Pressed nickel',(.54,.519,.481),.315,.941,.46,(.133,.008,.059))
    if orange:
        paint=finish('Orange enamel',(.799,.139,.014),.348,.097,.424,(.189,.009,.057))
        oxide=finish('Black pan head',(.048,.047,.048),.354,.858,.427,(.118,.007,.063))
        cast=finish('Bright nickel',(.602,.569,.531),.273,.951,.436,(.109,.007,.054))
        polymer=finish('Black grip',(.0106,.0109,.012),.384,0,.236,(.106,.004,.045))
        facing=finish('Fastener face',(.0087,.0091,.0103),.406,0,.338,(.117,.005,.043))
        neoprene=finish('Amber elastomer in reflected enamel',(.194,.036,.012),.455,0,.33,(.104,.009,.056))
    square('Pedal body',(0,-23,-17.5),(65.91,102.,27.5),1.77,paint)
    square('Tread',(0,-33,.97),(66.38,80.8,11.3),1.46,paint)
    bits=silver_grip() if early else grip()
    bush=guide()
    if early:
        for piece in bush:
            piece.scale=(.862,.92,1.)
    if orange:
        for piece in bush:
            piece.scale=(1.252,.834,.671)
            piece.location.y-=.084
    for part in bush+bits:
        part.location.y-=73.62
        part.location.z-=.64
    for sign,origin,sel in [(-1,0,'left'),(1,940,'right')]:
        hinge=make_pin(sign)
        jack=short_jack(sign) if early else make_jack(sign)
        if args.parts=='toe':
            continue
        slot=(origin,600,140,270)
        axis=(678,0.,0.)
        still(sel,slot,axis)
        if args.plates:
            show(hinge,False)
            still(sel+'-socket',slot,axis)
            show(jack,False)
            show(hinge,True)
            still(sel+'-axis',slot,axis)
            show(jack,True)
    if args.parts!='hinges':
        slot=(442,1702,196,150)
        target=(1736,-73.62,-.64)
        still('toe',slot,target)
        if args.plates:
            # On the OD-1 the shank extends through the open oval. A part of it
            # is behind the upper lip. Subtract the foreground silhouette there
            # so the hidden stem does not cover the guide in the layered view.
            for piece in bush:
                piece.is_holdout=early
                piece.visible_camera=early
            still('thumb',slot,target)
            for piece in bush:
                piece.is_holdout=False
                piece.visible_camera=True
            show(bits,False)
            still('bush',slot,target)
            show(bits,True)
    if args.save or args.scene_only:
        label={'od-1':'BOSS-OD-1','metal-zone':'BOSS-MT-2','ds-1':'BOSS-DS-1'}[args.model]
        bpy.ops.wm.save_as_mainfile(filepath=str((args.folder/(label+'.blend')).resolve()))
