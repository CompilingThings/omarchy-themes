# Clutch

An Omarchy theme of insect eggs up close, most of them half a millimetre across or less: a heap of southern armyworm
eggs ribbed like tiny melons, the orange egg of a common rose butterfly beaded with droplets, a clutch of marsh
fritillary eggs, the honeycomb egg of a purple-edged copper, the white net of a chalkhill blue's egg and a row of
ladybird eggs on a pine needle. A deep moss-black background, warm white text, fritillary gold as the accent, and the
window border turning from it into armyworm mint.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-armyworm` | Eggs of the southern armyworm (Spodoptera eridania), a moth whose caterpillars eat crops | 11 Jun 2014 | USGS Bee Inventory and Monitoring Lab, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Southern_armyworm_(Spodoptera_eridania),_eggs_2014-06-06-14.28.04_ZS_PMax_-_USGS_BIML.jpg) |
| `02-common-rose` | The egg of a common rose butterfly (Pachliopta aristolochiae), India | 19 Mar 2019 | Tapas Kapat, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Egg_of_Common_Rose_Butterfly.jpg) |
| `03-marsh-fritillary` | Eggs of the marsh fritillary butterfly (Euphydryas aurinia), focus stack of 16 images | 21 May 2011 | Gilles San Martin, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Euphydryas_aurinia_eggs.jpg) |
| `04-purple-edged-copper` | The egg of a purple-edged copper (Lycaena hippothoe) on sheep's sorrel, about 0.5 mm, 51 images through a microscope objective | 16 Jul 2011 | Gilles San Martin, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Lycaena_hippothoe_egg.jpg) |
| `05-chalkhill-blue` | The egg of a chalkhill blue (Polyommatus coridon) on a fescue leaf, 0.5 mm wide, 59 images through a microscope objective | 18 Nov 2011 | Gilles San Martin, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Polyommatus_coridon_egg.jpg) |
| `06-ladybird` | Ladybird eggs (perhaps Exochomus quadripustulatus) on a dried pine needle, Treignes, Belgium | 3 Jun 2012 | Gilles San Martin, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Ladybird_eggs_(7329084216).jpg) |

Facts on the labels come from each photo's Commons page. Eggs are a new subject here (Scale Wing has butterfly wings,
Compound Eye adult insects). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.58 to 3.08; the
highest, the armyworm eggs, is their fine ribs and the silk threads round them (checked at 1:1). Left out: corn earworm
eggs (grainy at screen size), a small skipper's egg (soft), and the eggs of three hairstreaks that looked too like the
purple-edged copper's.

```
src/build clutch       # the photos (~45 MB) download once into ~/.cache/omarchy-themes/clutch
./install clutch
omarchy theme set clutch
```

## Screensaver

![The Clutch screensaver](../../docs/images/screensavers/clutch.png)

`screensaver.txt` is the chalkhill blue's egg of the `05-chalkhill-blue` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- U.S. public domain: a work of the U.S. Geological Survey (01).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) and
  [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (02 to 06, which keep it).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160 (02 cut closer round the egg), and a label
added in the bottom right corner.
