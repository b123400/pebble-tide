# Tide

A Pebble watch face that's roughly the right time.

It looks like a normal digital watch, but the time rises and falls like the tide: sometimes a few minutes ahead, sometimes a few minutes behind. Each tide lasts 10 to 60 minutes and drifts up to 10 minutes from the real time, and every new tide has a different length and height, so you can't learn the pattern.

<p>
  <img src="screenshots/basalt.png" alt="Tide on Pebble Time showing 22:32">
  <img src="screenshots/chalk.png" alt="Tide on Pebble Time Round showing 22:42">
  <img src="screenshots/emery.png" alt="Tide on Pebble Time 2 showing 22:40">
</p>

Originally made for [Bangle.js](https://git.sr.ht/~not/bangle/tree/master/item/tide.js).

## Settings

In the Pebble app you can choose the background colour, the text colour and the font.

## Building

```bash
pebble build
pebble install --emulator basalt
```
