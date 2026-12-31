# Sine Wave

An endless sine wave scrolling through the Windows console. One file, 85 lines of C.

![A sine wave scrolling in the console](docs/media/preview.webp)

**C · Windows console · December 2022** · [Download for Windows](../../releases/tag/windows-build)

Each frame [draws a new point](main.c#L18-L22) on the right edge, and every 0.05 seconds [the whole picture moves](main.c#L24-L34) one step left. It uses the same 50×50 text screen as [falling-sand](https://github.com/samochreno/falling-sand).

To build it, open a Visual Studio developer prompt and run `cl main.c`.

---

[How this repository was put together](docs/HISTORY.md)
