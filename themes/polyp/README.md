# Polyp

An Omarchy theme of corals up close, the living animals rather than the stone: the white-tipped tentacles of a torch
coral and a hammer coral's anchor-shaped tips on a reef in the Philippines, orange sun coral polyps open to feed in
Indonesia, a frogspawn coral's violet beads, a branching hammer glowing green and lilac, and the folded green flesh of
an open brain coral. A deep sea-black background, cool white text, frogspawn violet as the accent, and the window
border turning from it into sun coral orange.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-torch-coral` | Torch coral (Euphyllia glabrescens), Anilao, Philippines | 22 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Coral_(Euphyllia_glabrescens),_Anilao,_Filipinas,_2023-08-22,_DD_64.jpg) |
| `02-hammer-coral` | Hammer coral (Euphyllia ancora), Anilao, Philippines | 22 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Coral_(Euphyllia_ancora),_Anilao,_Filipinas,_2023-08-22,_DD_77.jpg) |
| `03-sun-coral` | Sun coral (Tubastraea sp.), Nudi Falls, Lembeh Strait, Sulawesi, Indonesia | 16 Oct 2009 | Bernard Dupont, CC BY-SA 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Sun_Coral_(Tubastrea_sp.)_(6082720640).jpg) |
| `04-frogspawn-coral` | Frogspawn coral (Euphyllia divisa) | 26 Feb 2013 | Gdiggers, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Euphyllia_divisa.jpg) |
| `05-branching-hammer` | Branching hammer coral (Euphyllia paraancora) in a 20 litre home aquarium | 10 Dec 2014 | Ben Wagner, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Euphyllia_paraancora_(16285590286).jpg) |
| `06-open-brain-coral` | Open brain coral (Trachyphyllia geoffroyi) | 20 Feb 2010 | Will Thomas, CC BY 2.0 | [Commons](https://commons.wikimedia.org/wiki/File:Trachyphyllia_geoffroyi_,_macro.jpg) |

Facts on the labels come from each photo's Commons page. Living corals are a new subject here (Sea Garden has sea
anemones, their cousins). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.96 to 1.49. Left out:
a second torch coral in an aquarium (too like 01) and a sun coral skeleton on black.

```
src/build polyp       # the photos (~45 MB) download once into ~/.cache/omarchy-themes/polyp
./install polyp
omarchy theme set polyp
```

## Screensaver

![The Polyp screensaver](../../docs/images/screensavers/polyp.png)

`screensaver.txt` is the tentacles of the `01-torch-coral` wallpaper redrawn as braille text art (`src/asciiart.py`),
each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/),
  [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/) and
  [CC BY-SA 2.0](https://creativecommons.org/licenses/by-sa/2.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01 to 04, which keep it).
- [CC BY 2.0](https://creativecommons.org/licenses/by/2.0/): free to use and change with credit, a link to the licence,
  and a note of changes (05, 06).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
