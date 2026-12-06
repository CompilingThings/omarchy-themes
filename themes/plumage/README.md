# Plumage

An Omarchy theme of bird feathers up close: the eye of a peacock's tail feather shining blue and bronze, a flicker's
breast feather with a black spot made of thousands of barbs, a tiny head feather of a whooping crane, the jet black
and scarlet wing of a scarlet tanager, a warbler's folded wing and the soft face of a saw-whet owl. A deep black
background, warm white text, tanager scarlet as the accent, and the window border turning from it into peacock blue.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-peacock` | Detail of a peacock's tail feather, the eye | 11 May 2023 | Ermell, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Pfauenfeder_Detail-20230511-RM-163536.jpg) |
| `02-flicker` | A breast feather of a yellow-shafted flicker, from a bird found in Washington DC | 25 Jul 2013 | Sam Droege, USGS, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Yellow-shafted_Flicker_1,_U,_Breast_feather,_Washington_DC_2013-07-25-13.25.28_ZS_PMax_(9365352739).jpg) |
| `03-whooping-crane` | A tiny head feather of a whooping crane (Grus americana) from the captive flock at Patuxent Wildlife Research Center | 25 Sep 2012 | USGS Bee Lab, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Whooping_Crane_Feather_2012-09-25-16.33.16_ZS_PMax_(8025134925).jpg) |
| `04-scarlet-tanager` | The wing coverts of a scarlet tanager (Piranga olivacea) | 21 Apr 2014 | Sue Boo, USGS, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Scarlet_tanager,_feather_2014-04-21-14.06.59_ZS_PMax_(13966553812).jpg) |
| `05-warbler-wing` | The wing of a myrtle (yellow-rumped) warbler, Setophaga coronata | 6 May 2014 | USGS Bee Lab, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Myrtle_warbler,_wing,_dc_2014-05-06-14.28.24_ZS_PMax_(14146827353).jpg) |
| `06-saw-whet-owl` | The face of a northern saw-whet owl (Aegolius acadicus) | 5 May 2014 | USGS Bee Lab, U.S. public domain | [Commons](https://commons.wikimedia.org/wiki/File:Saw_whet,_face,_dc_2014-05-05-16.24.22_ZS_PMax_(13931962518).jpg) |

Facts on the labels come from each photo's Commons page. Five are focus stacks by the USGS Bee Inventory and
Monitoring Lab, works of the U.S. government and so in the public domain; their birds were museum specimens, most
found by volunteers in Washington DC. Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.97 to
8.96; the higher numbers are fine down and barbs (checked at 1:1). Left out: a raven feather and two peacock photos,
soft at screen size, and a dove feather and a grackle that the set did not need.

```
src/build plumage       # the photos (~90 MB) download once into ~/.cache/omarchy-themes/plumage
./install plumage
omarchy theme set plumage
```

## Screensaver

![The Plumage screensaver](../../docs/images/screensavers/plumage.png)

`screensaver.txt` is the flicker's breast feather of the `02-flicker` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- U.S. public domain: works of the U.S. Geological Survey (02 to 06).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01, which keeps it).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160 (02 set whole on black instead), and a label
added in the bottom right corner.
