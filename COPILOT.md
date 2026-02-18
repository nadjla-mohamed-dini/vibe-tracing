# COPILOT Prompts & Notes

Ce fichier recense les prompts utilisés pour générer chaque feature du projet.

Build (local):

```
gcc -O2 -std=c99 -Wall -Wextra -pedantic -o raytracer src/*.c
./raytracer    # génère out.png
```

Features implémentées

- feat/init-repo
	- Prompt: "Initialise le repo: README.md et .gitignore avec instructions de build."
	- Outcome: `README.md` and `.gitignore` added.

- feat/vec3
	- Prompt: "Génère `vec3.h` et `vec3.c` en C99 avec opérations vectorielles de base (add, sub, mul, scale, dot, cross, length, normalize, reflect)."
	- Outcome: `src/vec3.h` and `src/vec3.c` added.

- feat/ray
	- Prompt: "Génère `ray.h` et `ray.c` en C99 ; structure `Ray { origin, dir }` et fonction `ray_at(Ray, t)` qui retourne `origin + t*dir`."
	- Outcome: `src/ray.h` and `src/ray.c` added.

- feat/sphere
	- Prompt: "Génère `sphere.h` et `sphere.c` avec `Sphere` structure et `sphere_intersect()` retournant `HitRecord`."
	- Outcome: `src/sphere.h` and `src/sphere.c` added; intersection implemented.

- feat/camera
	- Prompt: "Génère `camera.h` et `camera.c` pour une caméra pinhole: `camera_init()` et `camera_get_ray()`."
	- Outcome: `src/camera.h` and `src/camera.c` added.

- feat/scene
	- Prompt: "Génère `scene.h` et `scene.c` avec `Scene` contenant un tableau de sphères, éclairage, background, et `scene_hit()` pour trouver le plus proche impact."
	- Outcome: `src/scene.h` and `src/scene.c` added; `scene_init_default()` creates sample spheres.

- feat/shade
	- Prompt: "Génère `shade.h` et `shade.c` pour calculer la couleur d'un rayon: ambient + lambert diffuse + hard shadows (un seul shadow ray)."
	- Outcome: `src/shade.h` and `src/shade.c` added; shading and shadow logic implemented.

- feat/render
	- Prompt: "Génère `render.h` et `render.c` pour allouer un framebuffer RGB et remplir pixel par pixel en appelant `camera_get_ray()` et `shade_ray()`."
	- Outcome: `src/render.h` and `src/render.c` added; single-sample render loop implemented.

- feat/png-writer
	- Prompt: "Génère `png_writer.h` et `png_writer.c` : encodeur PNG autonome utilisant des blocs DEFLATE 'stored' (pas de compression), avec CRC32 et Adler32 implémentés localement."
	- Outcome: `src/png_writer.h` and `src/png_writer.c` added; `png_write()` available.

- feat/main
	- Prompt: "Remplace `main.c` pour assembler la scène, initialiser la caméra, appeler le renderer et écrire `out.png` via `png_write()`. Supporte `-w -h -o` arguments."
	- Outcome: `src/main.c` updated; running `./raytracer` renders and writes `out.png`.

Notes
- Chaque feature a été implémentée comme un groupe de fichiers focalisé (règle: une feature = un commit).
- Build command used for local verification: `gcc -O2 -std=c99 -Wall -Wextra -pedantic -o raytracer src/*.c`.

Dernière exécution
- `./raytracer` a écrit `out.png` (800x600), taille: 1,440,773 octets.

Next steps: finaliser `SESSION.md` (scaffold ajouté) et éventuellement créer les commits Git par feature.


