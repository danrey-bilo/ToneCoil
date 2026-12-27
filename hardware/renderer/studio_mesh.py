"""Small offline Cycles studio for the 1:1 mechanical inserts.

Use Blender's bpy 5.2 LTS package. The model is specified in millimetres.
The desktop app and the standalone HTML use the finished passes only.
"""
import math
from math import cos, sin, pi
from pathlib import Path
import bpy
import bmesh
from mathutils import Vector

def setup(width, height, samples, threads=2, seed=76):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    s = bpy.context.scene
    s.unit_settings.system = 'METRIC'
    s.unit_settings.scale_length = .001
    s.render.engine = 'CYCLES'
    s.cycles.device = 'CPU'
    s.render.threads_mode = 'FIXED'
    s.render.threads = threads
    s.cycles.samples = samples
    s.cycles.use_denoising = False
    s.cycles.use_adaptive_sampling = False
    s.cycles.max_bounces = 5
    s.cycles.diffuse_bounces = 2
    s.cycles.glossy_bounces = 4
    s.cycles.caustics_reflective = False
    s.cycles.caustics_refractive = False
    s.cycles.sample_clamp_indirect = 4.
    s.cycles.seed = seed
    s.cycles.pixel_filter_type = 'BLACKMAN_HARRIS'
    s.cycles.filter_width = 1.37
    s.render.resolution_x = width
    s.render.resolution_y = height
    s.render.resolution_percentage = 100
    s.render.film_transparent = True
    s.render.image_settings.file_format = 'PNG'
    s.render.image_settings.color_mode = 'RGBA'
    s.render.image_settings.color_depth = '8'
    s.render.dither_intensity = .55
    s.view_settings.view_transform = 'AgX'
    s.view_settings.look = 'AgX - Medium High Contrast'
    s.world = bpy.data.worlds.new("Grey studio · open")
    s.world.use_nodes = True
    back = s.world.node_tree.nodes.get('Background')
    back.inputs["Color"].default_value = (.78,.85,1.,1.)
    back.inputs["Strength"].default_value = .23
    return s

def focus(obj, target):
    obj.rotation_euler = (Vector(target)-obj.location).to_track_quat('-Z','Y').to_euler()
    return obj

def camera(width, distance, degrees, elevation):
    s = bpy.context.scene
    a = math.radians(degrees)
    lens = bpy.data.cameras.new("Long focus")
    lens.clip_start, lens.clip_end = .1, 20000.
    lens.sensor_fit = 'HORIZONTAL'
    lens.lens = lens.sensor_width * distance / width
    s.camera = obj = bpy.data.objects.new("Camera", lens)
    s.collection.objects.link(obj)
    obj.location = (0, -distance*cos(a), elevation+distance*sin(a))
    return focus(obj, (0,0,elevation))

def softbox(name, xyz, wh, power, color, at=(0,0,6)):
    light = bpy.data.lights.new(name, type='AREA')
    light.shape = 'RECTANGLE'
    light.size, light.size_y = wh
    light.energy, light.color = power, color
    obj = bpy.data.objects.new(name,light)
    bpy.context.scene.collection.objects.link(obj)
    obj.location = xyz
    return focus(obj,at)

def finish(name, rgb, rough, metallic=0, spec=.5, grain=None):
    """Grain = (pitch in mm, peak to peak micro height, roughness spread)."""
    mat = bpy.data.materials.new(name)
    mat.diffuse_color = (*rgb,1)
    mat.use_nodes = True
    tree = mat.node_tree
    bs = tree.nodes.get('Principled BSDF')
    bs.inputs['Base Color'].default_value = (*rgb,1.)
    bs.inputs['Metallic'].default_value = metallic
    bs.inputs['Roughness'].default_value = rough
    bs.inputs['Specular IOR Level'].default_value = spec
    if grain:
        pitch, depth, width = grain
        tex = tree.nodes.new('ShaderNodeTexCoord')
        noise = tree.nodes.new('ShaderNodeTexNoise')
        noise.inputs['Scale'].default_value = 1./pitch
        noise.inputs['Detail'].default_value = 2.2
        noise.inputs['Roughness'].default_value = .49
        noise.noise_dimensions = '3D'
        tree.links.new(tex.outputs['Object'],noise.inputs['Vector'])
        bump = tree.nodes.new('ShaderNodeBump')
        bump.inputs['Distance'].default_value = depth
        bump.inputs['Strength'].default_value = .51
        tree.links.new(noise.outputs['Fac'],bump.inputs['Height'])
        tree.links.new(bump.outputs['Normal'],bs.inputs['Normal'])
        values = tree.nodes.new('ShaderNodeMapRange')
        values.inputs['To Min'].default_value = rough-width
        values.inputs['To Max'].default_value = rough+width
        tree.links.new(noise.outputs['Fac'],values.inputs['Value'])
        tree.links.new(values.outputs['Result'],bs.inputs['Roughness'])
    return mat

def mesh(name, verts, polygons, material=None, smooth=True):
    geo = bpy.data.meshes.new(name)
    geo.from_pydata(verts,[],polygons)
    geo.validate()
    geo.update()
    bm = bmesh.new()
    bm.from_mesh(geo)
    bmesh.ops.recalc_face_normals(bm,faces=list(bm.faces))
    bm.to_mesh(geo)
    bm.free()
    node = bpy.data.objects.new(name,geo)
    bpy.context.scene.collection.objects.link(node)
    if material:
        geo.materials.append(material)
    if smooth:
        for poly in geo.polygons:
            poly.use_smooth = True
    return node

def prism(name, outline, start, end, material=None, axis='z'):
    n = len(outline)
    p = [(x,v,z) if axis=='y' else (x,z,v)
         for v in (start,end) for x,z in outline]
    return rings(name,p,n,material)

def rings(name, p, n, material, closed=False):
    faces = [(j+i,j+(i+1)%n,(j+(i+1)%n+n)%len(p),(j+i+n)%len(p))
             for j in range(0,len(p) if closed else len(p)-n,n) for i in range(n)]
    if not closed:
        faces.extend([tuple(reversed(range(n))),tuple(range(len(p)-n,len(p)))])
    return mesh(name,p,faces,material)

def lathe(name, origin, rz, material=None, steps=96):
    x,y,z = origin
    pts = [(x+r*cos(a*2*pi/steps),y+r*sin(a*2*pi/steps),z+h)
           for r,h in rz for a in range(steps)]
    return rings(name,pts,steps,material)

def cut(obj, tool, op='DIFFERENCE'):
    bpy.context.view_layer.objects.active = obj
    mod = obj.modifiers.new(tool.name,'BOOLEAN')
    mod.operation = op
    mod.object = tool
    mod.solver = 'EXACT'
    bpy.ops.object.modifier_apply(modifier=mod.name)
    bpy.data.objects.remove(tool,do_unlink=True)

def edge(obj, radius=.1, steps=6, angle=.23, clamp=True, weighted=True):
    mod = obj.modifiers.new("Machined radius",'BEVEL')
    mod.width = radius
    mod.segments = steps
    mod.limit_method = 'ANGLE'
    mod.angle_limit = angle
    mod.use_clamp_overlap = clamp
    mod.harden_normals = True
    mod.miter_outer = 'MITER_ARC'
    mod.face_strength_mode = 'FSTR_AFFECTED'
    if weighted:
        normal = obj.modifiers.new("Face normals",'WEIGHTED_NORMAL')
        normal.keep_sharp = True
        normal.use_face_influence = True
    return obj

def apply(obj):
    bpy.context.view_layer.objects.active = obj
    for mod in list(obj.modifiers):
        bpy.ops.object.modifier_apply(modifier=mod.name)
    return obj

def render(path):
    s = bpy.context.scene
    output = Path(path).resolve()
    output.parent.mkdir(exist_ok=True,parents=True)
    s.render.filepath = str(output)
    bpy.ops.render.render(write_still=True)
