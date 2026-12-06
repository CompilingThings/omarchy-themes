# Carmine

An Omarchy theme of Victorian microscope slides. Between the 1860s and 1900, slide makers filled the blood vessels of
animal tissue with dye (often carmine, a red from cochineal insects) before cutting it into slices thin enough to see
through. David Linstead photographed these old slides in polarised light, which turns the tissue into fierce colour:
a mouse's nose bristling with whiskers, a cat's whisker in its skin, the hooked spines of a cat's tongue, a rabbit's
tongue, one fold of a cat's stomach and a rabbit's cerebellum, every tiny vessel traced in dye. A deep red-black
background, warm white text, carmine red as the accent, and the window border turning from it into the bright cyan
of the polarised light.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, when the slide was made, the photographer and the licence.

| Wallpaper | What it shows | Slide made | Source |
|---|---|---|---|
| `01-mouse-nose` | A transverse section through a mouse's head at the nose; slide by Thomas Russell | 1868–1901 | [Wellcome Collection](https://wellcomecollection.org/works/hgd5q2wx) |
| `02-whisker` | Cat skin with hairs, a whisker and their blood supply | before 1900 | [Wellcome Collection](https://wellcomecollection.org/works/v7pkykmk) |
| `03-cat-tongue` | A cross section of a cat's tongue; vessels injected with an iron or silver dye | 1870–1905 | [Wellcome Collection](https://wellcomecollection.org/works/wt65n8pb) |
| `04-rabbit-tongue` | A section of rabbit tongue; vessels injected with carmine | 1870–1905 | [Wellcome Collection](https://wellcomecollection.org/works/tzphhuyp) |
| `05-cat-stomach` | One fold (ruga) of a cat's stomach wall; slide by Professor Karl Thiersch, Leipzig | 1860s | [Wellcome Collection](https://wellcomecollection.org/works/qd5svzka) |
| `06-cerebellum` | A section of rabbit cerebellum; slide by Professor Karl Thiersch, Leipzig | 1860s | [Wellcome Collection](https://wellcomecollection.org/works/rrdtjtzr) |

All six photos are by David Linstead, from the Wellcome Collection in London, under CC BY 4.0. Facts on the labels
come from each picture's page there. Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 1.9 to
8.8; the higher numbers are the fine mesh of vessels (the flat areas are clean, checked at 1:1). Left out: a red
version of the cerebellum on white, a newborn dog's stomach, sweat ducts in the sole of a foot, and a silk moth
antenna (not a dyed slide).

```
src/build carmine       # the photos (~48 MB) download once into ~/.cache/omarchy-themes/carmine
./install carmine
omarchy theme set carmine
```

## Screensaver

![The Carmine screensaver](../../docs/images/screensavers/carmine.png)

`screensaver.txt` is the mouse's nose of the `01-mouse-nose` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each picture's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (all six). Credit: David Linstead, Wellcome Collection.

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (01 set whole on black
instead), and a label added in the bottom right corner.
