# ps3mio v0.9.6

> [!IMPORTANT]
> **The next update, v1.0, will be released in about a week. It will be tested on a real PS3 and will fix all the previous bugs.**

> [!CAUTION]
> **Please help me improve this app!**
>
> **If a bug happens:**
>
> 1. **Press "Enable log" at the bottom of the app settings (Settings > Advanced). The app will exit.**
> 2. **Open the app again. The log is now enabled for this session.**
> 3. **Trigger the bug.**
> 4. **Copy the log from `/dev_hdd0/game/PS3M00001/USRDIR/ps3mio/log.txt` to your device.**
> 5. **The log turns off by itself when you exit the app.**
>
> **Send your issues on the [Issues page](https://github.com/akram-vzx/ps3mio/issues) together with the log file.**

## Files
- `ps3mio.pkg` - the PS3 package.

## What is in it
- Stremio-style interface: Board, Discover, Library, Search, Addons, Settings.
- Login with your Stremio account and your own addons.
- Torrent streaming with a 10 second buffer before playback starts and after every stall.
- Arabic and English text with joined Arabic letters and right-to-left order, in the interface and in subtitles.
- Stremio-style player: layout, icons and clock.
- Continue Watching like Stremio (also items played without being added to the library, newest first) with a progress bar on each poster.
- Yellow check on watched episodes of a series.
- Stream rows show codec, seeders and file size.
- The PS3 package now installs under its own ID (PS3M00001), so it no longer replaces Movian-Next. Uninstall the older ps3mio build first.
- Posters that did not load on Android now load (no flickering).
- Login with phone: QR code page, the code is renewed every 2 minutes.
- Stream rows show "Seeders: N".
- Arabic subtitles: punctuation marks (? ! .) follow the right-to-left order.
- Network requests that the server resets ("Connection was reset by peer") are retried automatically, and failures are written to the log.
- Subtitle language settings in the app settings: preferred language, second preferred language, and an option to show only the preferred languages.
- A circular buffering indicator: the percentage counts up smoothly and moves as soon as peers connect and data arrives.
- Subtitle options inside the player: offset (100 ms steps), size, white or yellow, outline and shadow.

## Notes
- Built from the same sources as the Android test build. Please report problems in the Issues tab.
- The NTFS driver (reading NTFS-formatted USB drives) is left out of this build. Streaming over the network is not affected.
- The Android APK is not part of the releases. It is built by the "Engine - Android APK" workflow and found under Actions > Artifacts.
