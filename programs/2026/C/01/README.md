# Day 1 · Advent of Code 2026 in C

The trick is to **rank by frequency, then multiply the values**. In the example below, `8` appears six times, so it ranks first and contributes `8` to the product.

![The 21 numbers are counted by value. The three least frequent give 2 × 5 × 4 = 40 and the three most frequent give 8 × 3 × 7 = 168.](frequency.gif)

Both versions read [input.txt](input.txt) into a dynamic array. For each number, `count_or_append_element()` increments its counter or starts a new one at 1.

- [V1](main_v1.c) tracks the three most frequent values and multiplies them.
- [V2](main_v2.c) also finds the three least frequent values. It maintains both groups in a single pass over the counters, shifting entries into place without sorting the full list.
