# HID support component for devices using badge-bsp

Adds HID support to badge devices having a USB host connector, like Tanmatsu

## License

The contents of this repository are made available under the terms of the MIT license, see [LICENSE](LICENSE) for the full license text.

## Usage
- call `hid_init()` on startup
- call `handle_hid_events()` periodically to handle connect/disconnect events

A boot keyboard is turned into BSP scancodes and injected into the BSP input queue, so it arrives
wherever the built-in keyboard does and needs nothing further.

A gamepad has no boot protocol, so there is nothing to inject and it is polled instead:

```c
hid_gamepad_state_t pad;
if (hidhost_gamepad_get_state(&pad)) {
    if (pad.left)  { /* ... */ }
    if (pad.buttons & (1 << 0)) { /* ... */ }
}
```

`hidhost_gamepad_connected()` says whether one is plugged in at all. What the report descriptor
means is read by [badgeteam/hid-host](https://github.com/badgeteam/esp32-component-hid-host), which
works out where the axes, the hat switch and the buttons sit, so a pad this component has never seen
still works. `state.up` and its siblings merge a pushed stick, a hat switch and a d-pad wired as four
ordinary buttons; `state.dpad_up` and friends leave the stick out.
