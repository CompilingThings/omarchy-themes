# Ink

An Omarchy theme of octopus, cuttlefish and squid up close, the animals that change colour with their skin: the eye
of a gloomy octopus, the W-shaped pupil of a common cuttlefish, a flamboyant cuttlefish, a greater blue-ringed
octopus, the big eye of a bigfin reef squid, and a squid shining blue in the dark. An ink-black background, cool
white text, blue-ring blue as the accent, and the window border turning from it into cuttlefish gold.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-octopus-eye` | Eye of a gloomy octopus (Octopus tetricus) | 31 May 2013 | Sylke Rohrlach, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Gloomy_Octopus-Octopus_tetricus_(9141230054).jpg) |
| `02-cuttlefish-eye` | Head and eye of a common cuttlefish (Sepia officinalis) | uploaded 3 Sep 2013 | Olivier Dugornay (Ifremer), CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Seiche_(Sepia_officinalis)_(Ifremer_00568-68009_-_25131).jpg) |
| `03-flamboyant-cuttlefish` | Flamboyant cuttlefish (Ascarosepion pfefferi), Anilao, Philippines | 26 May 2014 | Rickard Zerpe, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Flamboyant_cuttlefish_(Ascarosepion_pfefferi)_(14217841147).jpg) |
| `04-blue-ringed-octopus` | Greater blue-ringed octopus (Hapalochlaena lunulata) | 1 Sep 2024 | Rickard Zerpe, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Greater_blue-ringed_octopus_(Hapalochlaena_lunulata).jpg) |
| `05-squid-eye` | Bigfin reef squid (Sepioteuthis lessoniana), Indonesia | 2 Jan 2014 | Rickard Zerpe, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Bigfin_reef_squid_(Sepioteuthis_lessoniana)_(14387776366).jpg) |
| `06-squid-glow` | Bigfin reef squid (Sepioteuthis lessoniana), Halmahera, Indonesia | 4 Jan 2017 | Rickard Zerpe, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Bigfin_reef_squid_(Sepioteuthis_lessoniana)_(32199935062).jpg) |

Facts on the labels come from each photo's Commons page, except the blue rings as a warning of a venomous bite
([Wikipedia: Blue-ringed octopus](https://en.wikipedia.org/wiki/Blue-ringed_octopus)). 02's page gives only its upload
date, so its label says so. Cephalopods are a new subject here (no other theme has octopus, cuttlefish or squid).
Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.09 to 2.14. Left out: octopus suckers
(grain 2.79), an octopus eye at an aquarium (2.49) and more squid from the same dives.

```
src/build ink       # the photos (~29 MB) download once into ~/.cache/omarchy-themes/ink
./install ink
omarchy theme set ink
```

## Screensaver

![The Ink screensaver](../../docs/images/screensavers/ink.png)

`screensaver.txt` is the squid of the `05-squid-eye` wallpaper redrawn as braille text art (`src/asciiart.py`), each
dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01, 03, 05, 06, which keep it).
- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) and [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/):
  free to use and change with credit, a link to the licence, and a note of changes (02, 04).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
