# Rock Bloom

An Omarchy theme of lichens up close, a fungus and an alga living as one: the branching stalks of a Cladonia, a grey
lichen crowded with black-lined cups, the scarlet caps of Cladonia coccifera, the crinkled fruiting bodies of a rock
lichen from Afghanistan, common sunburst lichen on Newfoundland rock and a leafy lichen set with brown saucers. A
slate-black background, pale lichen-white text, sunburst orange as the accent, and the window border turning from it
into lichen sage.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-pixie-cup` | A Cladonia lichen (named on its page as pixie cup lichen), Killarney, Ontario | 13 Sep 2018 | Ryan Hodnett, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Pixie_Cup_Lichen_(Cladonia_sp.)_-_Killarney,_Ontario_2018-09-13_(01).jpg) |
| `02-black-cups` | A lichen with black-lined cups (apothecia, where its spores form), London, Ontario | 12 Apr 2015 | Ryan Hodnett, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Lichen_-_London,_Ontario.jpg) |
| `03-red-caps` | Cladonia coccifera, a cup lichen with scarlet spore-bearing tips | 9 Jun 2022 | Dmytro Leontyev, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Lichen_Cladonia_coccifera.jpg) |
| `04-rock-rosette` | Apothecia of Rhizoplaca melanophthalma, a rock lichen, from a sample collected in Paktia, Afghanistan | 22 Sep 2018 | Felix Schumm, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Rhizoplaca_melanophthalma_apothecia.jpg) |
| `05-sunburst` | Common sunburst lichen (Xanthoria parietina), Mobile, Newfoundland | 9 Aug 2019 | Ryan Hodnett, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Common_Sunburst_Lichen_(Xanthoria_parietina)_-_Mobile,_Newfoundland_2019-08-09_(01).jpg) |
| `06-brown-saucers` | A leafy lichen with brown apothecia on old wood, Kitchener, Ontario | 6 May 2018 | Ryan Hodnett, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Lichen_-_Kitchener,_Ontario_08.jpg) |

Facts on the labels come from each photo's Commons page; where a page does not name the species, the label does not
either. Lichens are a new subject here. Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.66 to
1.65. Left out: a lichen rosette (grainy at screen size), reindeer lichen in grass (busy), and an orange crust lichen
and green pixie cups that repeated the sunburst and the red caps.

```
src/build rock-bloom       # the photos (~48 MB) download once into ~/.cache/omarchy-themes/rock-bloom
./install rock-bloom
omarchy theme set rock-bloom
```

## Screensaver

![The Rock Bloom screensaver](../../docs/images/screensavers/rock-bloom.png)

`screensaver.txt` is the scarlet-capped Cladonia of the `03-red-caps` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes (03).
- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): the same, and changed versions must keep the same
  licence (01, 02, 04, 05, 06, which keep it).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160 (04 cut a little closer to leave out a scale
bar), and a label added in the bottom right corner.
