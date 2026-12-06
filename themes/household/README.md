# Household

An Omarchy theme of things from around the house under the microscope: the back of a pair of jeans, the outer layer
of a medical face mask in polarised light, black nylon stockings, grains of building sand, ibuprofen crystals in
polarised light and caffeine growing as fibres. A cool near-black background, pale blue-white text, the indigo of the
denim as the accent, and the window border turning from it into the gold of the mask's fibres.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-denim` | Denim (the underside) under the microscope | 10 Oct 2019 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%94%D0%B6%D0%B8%D0%BD%D1%81%D0%BE%D0%B2%D0%B0%D1%8F_%D1%82%D0%BA%D0%B0%D0%BD%D1%8C_(%D0%B8%D0%B7%D0%BD%D0%B0%D0%BD%D0%BE%D1%87%D0%BD%D0%B0%D1%8F_%D1%81%D1%82%D0%BE%D1%80%D0%BE%D0%BD%D0%B0).jpg) |
| `02-face-mask` | The outer layer of a medical face mask, crossed polarisers and a retarder | 19 Sep 2020 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%92%D0%BD%D0%B5%D1%88%D0%BD%D0%B8%D0%B9_%D1%81%D0%BB%D0%BE%D0%B9_%D0%BC%D0%B5%D0%B4%D0%B8%D1%86%D0%B8%D0%BD%D1%81%D0%BA%D0%BE%D0%B9_%D0%BC%D0%B0%D1%81%D0%BA%D0%B8_(%D0%BF%D0%BE%D0%BB%D1%8F%D1%80%D0%B8%D0%B7%D0%B0%D1%86%D0%B8%D1%8F).tif) |
| `03-stockings` | 40-denier nylon stockings under a microscope | 15 Apr 2021 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%A7%D0%B5%D1%80%D0%BD%D1%8B%D0%B5_%D1%87%D1%83%D0%BB%D0%BA%D0%B8.jpg) |
| `04-sand` | Grains of yellow building sand, each one a focus stack, reflected light | 24 Jun 2018 | Alexander Klepnev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:%D0%9F%D0%B5%D1%81%D1%87%D0%B8%D0%BD%D0%BA%D0%B8-1._%D0%96%D0%B5%D0%BB%D1%82%D1%8B%D0%B9_%D1%81%D1%82%D1%80%D0%BE%D0%B8%D1%82%D0%B5%D0%BB%D1%8C%D0%BD%D1%8B%D0%B9_%D0%BF%D0%B5%D1%81%D0%BE%D0%BA.jpg) |
| `05-ibuprofen` | Ibuprofen crystals in polarised light | 30 Dec 2022 | Janek Lass, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Ibuprofen-crystals-polarized-light-microscopy.jpg) |
| `06-caffeine` | Fibrous caffeine crystals, dark field, 11 x 7 mm across | 20 Jul 2010 | Zephyris, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:CaffeineCrystals_Fibrous_10xDarkField.jpg) |

Facts on the labels come from each photo's Commons page. The denim, mask, stockings and sand are Commons featured
pictures taken through a microscope; the ibuprofen and caffeine photos are featured pictures of crystals and dark-field
images. The mask photo's original is a 8712-pixel TIFF that Commons would not serve to the build (HTTP 429, three tries
11 minutes apart), so the build uses Commons' own 3840 x 2560 JPEG rendering of it, enough for a 4K screen as it is.

The photos were chosen from the unused 4K photos of everyday things in Wikimedia Commons' featured microscopy and
crystal pictures; activated charcoal was left out (too plain). Fabrics, sand, ibuprofen and caffeine are new to these
themes (Prism has aspirin, Bedrock rock slices). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440):
1.0 to 2.9, and 4.6 for the mask, which at true size is the fine, sharp texture of its fibres, not noise. The sand
shows three of the photo's six rows of grains, whole, on black; the ibuprofen crystal is set whole on black with an
oval fade, as its photo's edges are dark blue.

```
src/build household         # the photos (~93 MB) download once into ~/.cache/omarchy-themes/household
./install household
omarchy theme set household
```

## Screensaver

![The Household screensaver](../../docs/images/screensavers/household.png)

`screensaver.txt` is part of the `03-stockings` wallpaper redrawn as braille text art (`src/asciiart.py`), each dot in the nearest of
the theme's colours. `./install` copies it with the theme; once [extras/screensaver](../../extras/screensaver/README.md)
is set up, Omarchy's screensaver shows it with an animated effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (01 to 05).
- [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/): the same, and changed versions must keep the same
  licence (06, which keeps it).

Changes made to every photo: cropped to 16:9 round its middle and scaled to 3840 x 2160 (04 and 05 set whole on
black instead), and a label added in the bottom right corner.
