# Petal

An Omarchy theme of the skin of flowers under the microscope: a geranium petal's veins and the cells on its underside
in polarised light, a hollyhock petal, one tiny ribwort plantain flower in dark-field light, a lipstick plant flower,
and the shepherd's purse seed pod a flower leaves behind. A violet-black background, pale pink-white text, the
magenta of the geranium's veins as the accent, and the window border turning from it into the cyan between its cells.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-geranium-veins` | A tiny fragment of a geranium petal with three veins, polarised light, 25x | 3 Jun 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:P%C5%82atek_bodziszka.jpg) |
| `02-geranium-cells` | The cells of a geranium petal's underside, polarised light, 400x | 4 Jun 2019 | MarekMiś, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:P%C5%82atek_bodziszka,_epiderma.jpg) |
| `03-hollyhock` | A pink hollyhock (stockrose) petal, reflected light | 21 Oct 2020 | Kirill Mikhaylyuk, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:MKA0006.jpg) |
| `04-plantain` | One ribwort plantain flower, about 4 mm long, dark field | 17 Aug 2021 | Sylwiaxak, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Plantago_lanceolata_-_flower_-_dark_field_microscopic_photo.jpg) |
| `05-lipstick-plant` | An Aeschynanthus (lipstick plant) flower and its stamens | 6 Mar 2023 | Gower, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Aeschynanthus_sp._stamen.jpg) |
| `06-shepherds-purse` | A shepherd's purse seed pod cut through, dark field | 17 Aug 2021 | Sylwiaxak, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Capsella_bursa-pastoris_-_cross-section_through_seed_pods_-_dark_field_microscopic_photo.jpg) |

Facts on the labels come from each photo's Commons page. A cut-open Turnera flower was tried and left out: at 4K
its stereo-microscope photo is soft. Petals, their cells and seed pods are new to these themes (Green Room has the
cells of leaves; Stamen the stamens and pistils of other flowers). Grain at screen size (`src/grain.py`, Immerkaer
sigma at 2560 x 1440): 0.12 to 1.38, and 3.76 for the hollyhock, which at true size is the sparkle of its petal's
cells in reflected light, not noise. The plantain flower is set whole on black, left of centre; the lipstick plant
and its pale table get a dark panel behind the label.

```
src/build petal             # the photos (~107 MB) download once into ~/.cache/omarchy-themes/petal
./install petal
omarchy theme set petal
```

## Screensaver

![The Petal screensaver](../../docs/images/screensavers/petal.png)

`screensaver.txt` is the plantain flower of the `04-plantain` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (all six).

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (04 set whole on black
instead), and a label added in the bottom right corner.
