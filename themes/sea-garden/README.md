# Sea Garden

An Omarchy theme of sea anemones: a corkscrew tentacle anemone on the sand at Anilao, Red Sea clownfish in a
magnificent anemone, a fish-eating anemone half closed off California, the swollen tips of a bubble-tip anemone, a
plumose anemone on its tall stalk and a Clark's anemonefish among orange tentacles. A deep sea-black background, pale
foam-white text, clownfish orange as the accent, and the window border turning from it into bubble-tip teal.

Each wallpaper has a small label in the bottom right corner (bottom right because terminal text keeps to the
left): what it is, one line in plain words, the date the photo's page gives, the photographer and the licence.

| Wallpaper | What it shows | Date | Photographer, licence | Source |
|---|---|---|---|---|
| `01-corkscrew` | A corkscrew tentacle sea anemone (Macrodactyla doreensis), Anilao, Philippines | 24 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:An%C3%A9mona_(Radianthus_doreensis),_Anilao,_Filipinas,_2023-08-24,_DD_178.jpg) |
| `02-magnificent` | Red Sea clownfish (Amphiprion bicinctus) in a magnificent sea anemone (Heteractis magnifica), Red Sea, Egypt | 17 Apr 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Peces_payaso_(Amphiprion_bicinctus)_en_una_an%C3%A9mona_magn%C3%ADfica_(Heteractis_magnifica),_mar_Rojo,_Egipto,_2023-04-17,_DD_44.jpg) |
| `03-fish-eating` | A partly closed fish-eating anemone (Urticina piscivora), Eric's Pinnacle, Carmel Bay, California | 11 Jul 2009 | UnderwaterWorldSharedFreely, CC0 | [Commons](https://commons.wikimedia.org/wiki/File:Partially_closed_fish-eating_anemone_(Urticina_piscivora)_Erics_Pinnacle_07657.jpg) |
| `04-bubble-tip` | A bubble-tip anemone (Entacmaea quadricolor), Anilao, Philippines | 24 Aug 2023 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:An%C3%A9mona_burbuja_(Entacmaea_quadricolor),_Anilao,_Filipinas,_2023-08-24,_DD_132.jpg) |
| `05-plumose` | A plumose anemone (Metridium senile) at the Scarborough SEA LIFE Sanctuary, England | 26 Aug 2018 | Emőke Dénes, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Vi_-_Metridium_senile_-_4.jpg) |
| `06-clarks-anemonefish` | A Clark's anemonefish (Amphiprion clarkii) in a magnificent sea anemone, Ad Dimaniyat Islands, Oman | 16 Aug 2024 | Diego Delso, CC BY-SA 4.0 | [Commons](https://commons.wikimedia.org/wiki/File:Pez_payaso_de_cola_amarilla_(Amphiprion_clarkii)_en_una_an%C3%A9mona_magn%C3%ADfica_(Heteractis_magnifica),_islas_Ad_Dimaniyat,_Om%C3%A1n,_2024-08-16,_DD_61.jpg) |

Facts on the labels come from each photo's Commons page. Sea anemones are a new subject here (Sea Slug has sea
slugs on the reef, not anemones). Grain at screen size (`src/grain.py`, Immerkaer sigma at 2560 x 1440): 0.34 to 2.05.
Left out: a beadlet-like red anemone (soft at screen size) and a pink Urticina eques (grainy at screen size).

```
src/build sea-garden       # the photos (~56 MB) download once into ~/.cache/omarchy-themes/sea-garden
./install sea-garden
omarchy theme set sea-garden
```

## Screensaver

![The Sea Garden screensaver](../../docs/images/screensavers/sea-garden.png)

`screensaver.txt` is the red column and white tentacles of the `03-fish-eating` wallpaper redrawn as braille text art
(`src/asciiart.py`), each dot in the nearest of the theme's colours. `./install` copies it with the theme; once
[extras/screensaver](../../extras/screensaver/README.md) is set up, Omarchy's screensaver shows it with an animated
effect (laser etch, matrix rain, VHS glitch and others).

## Credits and licences

Every wallpaper carries its photographer and licence on its label; the table above links each photo's page.

- [CC BY-SA 4.0](https://creativecommons.org/licenses/by-sa/4.0/): free to use and change with credit, a link to the
  licence, and a note of changes, and changed versions must keep the same licence (01, 02, 04, 05, 06, which keep it).
- [CC0](https://creativecommons.org/publicdomain/zero/1.0/): no rights reserved (03).

Changes made to every photo: cropped to 16:9 and scaled to 3840 x 2160, and a label added in the bottom right corner.
