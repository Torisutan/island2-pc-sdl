# Code of other projects

Each under its own licence. The licence of this repository does not apply to them.

| Folder | What | From | Licence | Changes |
|---|---|---|---|---|
| `khronos` | Types and numbers of Vulkan (`src/platform/vulkan`). Of the video part only what `vulkan_core.h` asks for | Vulkan SDK 1.4.370.0, https://github.com/KhronosGroup/Vulkan-Headers | Apache 2.0 or MIT | None |
| `minimp3` | Decodes MP3 and the sound of the movies, MPEG layer 2 (`src/platform/sound/Voice.cpp`) | https://github.com/lieff/minimp3, commit 43ca0d8b20ff6a03c69de11f355364fc290c0cb7 | Public domain (CC0) | None |
| `pl_mpeg` | Splits the MPEG-1 movies into pictures and sound and decodes the pictures (`src/platform/movie/Movie.cpp`) | https://github.com/phoboslab/pl_mpeg, commit c871f2be022ece7ef4f64230b4fb8e1fb9eb6023, by Dominic Szablewski; taken from racers2-pc-sdl | MIT, https://opensource.org/license/mit | Six shifts that C++ does not define, marked `racers2:`; and a test against damaged movies, marked `island2:` |

## MIT licence of pl_mpeg

Copyright (c) Dominic Szablewski, https://phoboslab.org

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
