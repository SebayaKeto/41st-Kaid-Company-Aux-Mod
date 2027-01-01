# 41st Base Kit: how to install these files

P = the repo's `PUBLISHED MODPACK\41st_Props`

- `p3d\`      208 MLOD models plus their `model.cfg`. Binarize all of them, output goes to `P\BaseKit\`
- `tex\`      PNG textures. Convert each with ImageToPAA to `P\BaseKit\data\<same name>.paa`
- `BaseKit\`  rvmats, functions, hpp files. Copy as they are to `P\BaseKit\`
- `Previews\` 457 jpg files. Copy to `P\BaseKit\Previews\`
- `Walls\walls_3den.hpp` replaces `P\Walls\walls_3den.hpp`
- `config.cpp` replaces `P\config.cpp`

`config.cpp` is the live file (md5 8708cb89d7aef04039bf564ca5925555) plus new entries only.
If the live file has a different md5, stop and report before replacing it.
