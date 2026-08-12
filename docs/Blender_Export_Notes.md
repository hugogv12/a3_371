# Blender -> OBJ Notes

Use your own Blender chair for submission.

Before exporting:

1. Save the `.blend`.
2. Select the complete chair.
3. Apply transforms if appropriate, especially Scale.
4. Export Wavefront OBJ.
5. Apply modifiers during export if your Blender version exposes that option.
6. Triangulate during export if available; the loader also handles quads/ngons.
7. Replace `assets/chair.obj` with the exported OBJ.
8. Run the program and verify the real model.

The OpenGL loader ignores materials, textures, UVs, and normals because the required OpenGL display is wireframe only.

If your chair appears rotated because of Blender/OpenGL axis conventions, correct the orientation in Blender before the final export rather than hiding a modeling/export problem with arbitrary OpenGL rotation.
