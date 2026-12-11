# MiSTer_component

Build the alternate executable from the root of this Main_MiSTer branch with the ARM GNU 10.2.1 hard-float toolchain on PATH.

```sh
export SOURCE_DATE_EPOCH=$(git show -s --format=%ct HEAD)
make -j4 MAKEFLAGS= MiSTer_component
sha256sum MiSTer_component
```

Copy the executable to `/media/fat/MiSTer_component`. Keep the stock `MiSTer` & any existing `MiSTer_groovy` executable alongside it. Install the display-specific MCL file under `/media/fat/gamma/`. Enable the executable for each compatible core in MiSTer.ini.

```ini
[MegaDrive]
main=MiSTer_component
vga_mode=ypbpr
vga_scaler=0
forced_scandoubler=0
```

Open **Video Processing**, choose the filename row & select an MCL file. The uploader shows progress between completed SPI transactions. The status row toggles correction. **Active** means extended hardware reports the corrected route selected. **Mode bypass** means the image loaded but the current route uses legacy video. **Loaded, off** keeps the validated table on extended cores. Older compatible cores report **On (unconfirmed)** because their acknowledgement lacks physical-route feedback. A stock core displays **Unsupported**. An invalid file or failed transfer returns the output to legacy video.

`component_config.cpp` uses the effective core name from `user_io_get_core_name()`. A normal Mega Drive selection writes `/media/fat/config/MegaDrive_component.cfg`. A core-name override uses its own prefix. The settings record is one enable byte followed by a 1,024-byte NUL-terminated path field. The older configuration format is readable by both executables. Use the same executable under an `[NES]` INI section for a component-enabled NES build. Remove the per-core executable override or set `main=MiSTer` & reload the stock core to restore stock operation.

## SPI protocol

Only an 8-bit-interface core returning exactly `C301` to `006D` enters the loader. Each command opens one UIO transaction, sends its payload as 16-bit words & deselects before any OSD operation. The loader disables output, waits for write permission, begins an upload, streams 154 offset-addressed chunks, commits the CRC32 & checks the acknowledgement. A full chunk contains 98 words including the command & vertex offset. The filename parser checks the 16-byte header, exact payload length, 12-bit channel range & little-endian CRC. No interpolation runs on the ARM.

`006E` reads status. A `C3` status prefix advertises extended mode & selection feedback. Earlier cores use the legacy low status bits. Extended hardware accepts retained-table soft toggles in the capability transaction. Commands `006F` through `0072` perform BEGIN, DATA, COMMIT & DISABLE. MD+ uses `0060` through `0062` in its original implementation. Other stock cores reuse some payload command numbers, including MSX network commands & the SGI network interface. The capability probe precedes every component configuration load. A future core needs its own extension-command collision audit & a framing test before it can advertise support.

## Regression commands

Run these in the Main checkout with the MCL path as an argument to both programs.

```sh
c++ -std=c++14 -Wall -Wextra -Werror -I. -Ilib/miniz -Ilib/libchdr/include \
  component_file.cpp component_config.cpp tests/component/component_config_test.cpp -o /tmp/component-config-test
/tmp/component-config-test "$PROFILE"
c++ -std=c++14 component_file.cpp tests/component/component_trace.cpp -o /tmp/component-trace
/tmp/component-trace "$PROFILE" > /tmp/component-traffic.txt
```

The config test exercises the production parser, persistence & uploader against SPI and file doubles for stock, legacy & extended cores. The FPGA regression replays the generated transactions against the real RTL. Native tests cover core switches, saved settings, an invalid file, all 101 percent readings, retained-table toggles & mode changes. Replace the native compiler with the ARM hard-float C++ compiler to repeat the tests under qemu-arm with the matching sysroot.

## Reference basis

The parser, single-buffer upload & on-disk record derive from Groovy_MiSTer revision `c589589a67e82dea1149c59fda66076253bd5329`, under `hps_linux/src/component_file.*` & `component_config.*`. Menu placement & core initialization use this Main revision's `HandleUI` & `user_io_init`. Mega Drive, Mega CD, MD+ streaming & stock gamma keep their original Main implementations.
