# Shell Cabinet

An Omarchy theme of seashells photographed like a museum drawer, each from five or six sides on black: a marbled
cone, a tiger cowry, a Venus comb murex with its rows of spines, a Madras harp, the orange form of a thorny oyster and
Gualtieri's sundial, wound in a flat spiral. A true black background, warm ivory text, cowry amber as the accent, and
the window border turning from it into harp coral.

All six photos are by H. Zell, from the shells of his own collection. Each wallpaper has a small label in the bottom
right corner (bottom right because terminal text keeps to the left): what it is, one line in plain words, the date
the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-marbled-cone` | Marbled cone (Conus marmoreus), 9 cm, Indo-Pacific | 11 Oct 2010 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Conus_marmoreus_01.jpg) |
| `02-tiger-cowry` | Tiger cowry (Cypraea tigris pardalis), 7.5 cm, Indo-Pacific | 20 Apr 2011 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Cypraea_tigris_01.JPG) |
| `03-venus-comb` | Venus comb murex (Murex pecten), 13.5 cm, Philippines | 5 Jan 2011 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Murex_pecten_001.JPG) |
| `04-madras-harp` | Madras harp (Harpa davidis), 6 cm, Indian Ocean | 30 Jul 2011 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Harpa_davidis_01.JPG) |
| `05-thorny-oyster` | Variegated thorny oyster (Spondylus variegatus), orange form, right valve, 6.6 cm, Philippines | 2 Jun 2024 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Spondylus_variegatus_03.jpg) |
| `06-sundial` | Gualtieri's sundial (Architectonica gualtierii), 3.5 cm across, Philippines | 10 Jun 2018 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Architectonica_gualtierii_01.JPG) |

Facts on the labels come from each photo's Commons page. Seashells are a new subject here. Each plate is set whole,
9/10 of the screen high, left of centre on black, and the two wide plates (05, 06) a little narrower so they stay
inside a 3:2 screen. Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.03 to 0.24, the plates
being 6000 to 12800 pixels wide. Left out: H. Zell's glory-of-the-sea cone and strawberry top (too like the marbled
cone), and museum shots behind glass.

```
src/build shell-cabinet       # the photos (~72 MB) download once into ~/.cache/omarchy-themes/shell-cabinet
./install shell-cabinet
omarchy theme set shell-cabinet
```

## Screensaver

![The Shell Cabinet screensaver](../../docs/images/screensavers/shell-cabinet.png)

`screensaver.txt` is the three spined views of the `03-venus-comb` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (all six, which keep it).

Changes made to every photo: scaled down and set on a black 3840 x 2160 field, edges faded into it, and a label added
in the bottom right corner.
