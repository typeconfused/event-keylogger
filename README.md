# event-keylogger
Just a PoC `/dev/input/event*` keylogger in `C` for *everything in Linux is a file* demo purposes.

```bash
$ ls -l /dev/input/by-path/platform-i8042-serio-0-event-kbd 
lrwxrwxrwx 1 root root 9 May 30 10:10 /dev/input/by-path/platform-i8042-serio-0-event-kbd -> ../event3
```

```bash
$ sudo cat /dev/input/event3 | xxd
00000000: d649 1a6a 0000 0000 143a 0200 0000 0000  .I.j.....:......
00000010: 0400 0400 1c00 0000 d649 1a6a 0000 0000  .........I.j....
00000020: 143a 0200 0000 0000 0100 1c00 0000 0000  .:..............
00000030: d649 1a6a 0000 0000 143a 0200 0000 0000  .I.j.....:......
```

`/usr/include/linux/input.h`
```cpp
struct input_event {
#if (__BITS_PER_LONG != 32 || !defined(__USE_TIME_BITS64)) && !defined(__KERNEL__)
	struct timeval time;
#define input_event_sec time.tv_sec
#define input_event_usec time.tv_usec
#else
	__kernel_ulong_t __sec;
#if defined(__sparc__) && defined(__arch64__)
	unsigned int __usec;
	unsigned int __pad;
#else
	__kernel_ulong_t __usec;
#endif
#define input_event_sec  __sec
#define input_event_usec __usec
#endif
	__u16 type;
	__u16 code;
	__s32 value;
};
```

```bash
gcc -Wall -Wextra -g -o keylogger keylogger.c
```

```bash
$ sudo ./keylogger /dev/input/event3
```

```bash
$ tail -f keylog.txt
[1780122527.384413] Key 2 PRESSED
[1780122527.453704] Key 2 RELEASED
[1780122528.497102] Key 3 PRESSED
[1780122528.593158] Key 3 RELEASED
[1780122528.913666] Key 4 PRESSED
[1780122529.000795] Key 4 RELEASED
[1780122529.243295] Key 5 PRESSED
[1780122529.348239] Key 5 RELEASED
[1780122529.676590] Key 6 PRESSED
[1780122529.754817] Key 6 RELEASED
[1780122530.025488] Key 7 PRESSED
[1780122530.139443] Key 7 RELEASED
[1780122530.322018] Key 8 PRESSED
[1780122530.462594] Key 8 RELEASED
[1780122530.620950] Key 9 PRESSED
[1780122530.734980] Key 9 RELEASED
[1780122530.877228] Key 0 PRESSED
[1780122530.964321] Key 0 RELEASED
[1780122531.912131] Key A PRESSED
[1780122531.990316] Key A RELEASED
[1780122532.374150] Key S PRESSED
[1780122532.443489] Key S RELEASED
[1780122532.726743] Key D PRESSED
[1780122532.831697] Key D RELEASED
[1780122534.261901] Key F PRESSED
[1780122534.357932] Key F RELEASED
[1780122534.879420] Key G PRESSED
[1780122534.948732] Key G RELEASED
[1780122536.397207] Key C PRESSED
[1780122536.457624] Key C RELEASED
```

## References

- `/usr/include/linux/input-event-codes.h`
- https://www.kernel.org/doc/html/v4.15/input/event-codes.html

