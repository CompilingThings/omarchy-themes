# Blue Fleet

An Omarchy theme of the drifters that live on the surface of the open ocean and wash up on beaches, often all
together: a Portuguese man o' war, the float of a blue button and a blue button with its tentacles spread, a
by-the-wind sailor with its clear sail, a glowing pyrosome in open water, and the shells of the violet sea snail that
hunts them. A deep ocean-black background, cool white text, man o' war pink as the accent, and the window border
turning from it into blue button blue.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-man-o-war` | Portuguese man o' war (Physalia physalis), Praia do Ril, Burela, Galicia, Spain | 25 Aug 2024 | Fernando Losada Rodríguez, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Physalia_physalis.009_-_Praia_do_Ril_(Burela).jpg) |
| `02-blue-button` | Float of a blue button (Porpita porpita), about 1.5 cm across, Uthandi Beach, Chennai, India | 4 Jan 2021 | Timothy A. Gonsalves, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Blue_Button_Porpita_Porpita_Uthandi_Jan21_D72_19405.jpg) |
| `03-by-the-wind-sailor` | A beached by-the-wind sailor (Velella velella) | 27 Jul 2014 | Evan Baldonado, CC BY 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Beached_by-the-wind_sailor_(Velella_velella).jpg) |
| `04-pyrosome` | A pyrosome, a pelagic colonial tunicate, off Atauro Island, Timor-Leste | 23 Jul 2005 | Nick Hobgood, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Tunicate_off_Atauro_island.jpg) |
| `05-blue-button-tentacles` | Blue button (Porpita porpita), Thotlakonda beach, Visakhapatnam, India | 24 Dec 2012 | Adityamadhav83, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:(Porpita_porpita)_Blue_button_in_Bay_of_Bengal_01.JPG) |
| `06-violet-sea-snail` | Shells of the violet sea snail (Janthina janthina), 2.3 cm, from São Vicente, Cape Verde | 31 Dec 2012 | H. Zell, CC BY-SA 3.0 | [Commons](https://commons.wikimedia.org/wiki/File:Janthina_janthina_01.JPG) |

Facts on the labels come from each photo's Commons page, except that the violet sea snail floats on a raft of
bubbles and feeds on the blue drifters ([Wikipedia: Janthina janthina](https://en.wikipedia.org/wiki/Janthina_janthina)).
The blue fleet is a new subject here (Deep Sea has true jellyfish; these are siphonophores, hydrozoans, a tunicate and
a snail). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.30 to 1.81. Left out: a by-the-wind
sailor's sail on its own (grain 3.05) and more man o' war photos from the same beach.

```
src/build blue-fleet       # the photos (~56 MB) download once into ~/.cache/omarchy-themes/blue-fleet
./install blue-fleet
omarchy theme set blue-fleet
```

## Screensaver

![The Blue Fleet screensaver](../../docs/images/screensavers/blue-fleet.png)

`screensaver.txt` is the pyrosome of the `04-pyrosome` wallpaper redrawn as braille text art (`src/asciiart.py`), each
dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/) and
  [CC BY-SA 3.0](https://creativecommons.org/licenses/by-sa/3.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01, 02, 04, 05, 06, which keep it).
- [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): free to use and change with credit, a link to the licence,
  and a note of changes (03).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160 (06 set whole on a black field instead), and a
label added in the bottom right corner.
