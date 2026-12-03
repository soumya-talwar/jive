# JIVE

### A hairpin that tells people when to ask me for a jive dance

I built a wearable hairpin for social dancing that lets me broadcast whether I'm available for the next dance or not.

The hairpin has two states — **LET'S DANCE** and **ASK LATER** — which I can toggle using a button. The current state is displayed on the hairpin so that people at a social can see whether I'm available before asking me for a dance.

## How it works

The hairpin is built by stacking a **LILYGO T-Display-S3** board, an **800mAh 3.7V LiPo battery**, a **3mm acrylic base plate**, and an **alligator hairclip**.

One button powers the device on and off, while the other toggles between the two availability states.

The display uses large scrolling text to ensure visibility across the dance floor, and a custom Google Sans Bold font, converted to a TFT_eSPI-compatible `.vlw` file using the font conversion utility included with TFT_eSPI's Processing tools.

## Built with

- **LILYGO T-Display-S3**
- **TFT_eSPI**
- **Arduino / C++**
- **800mAh 3.7V LiPo battery**
- **3mm acrylic plate**
- **Alligator hair clip**
