# LCS Dynamic Programming Animation in C

**Name:** Sehajpreet Singh  
**GitHub:** Sehajpreet1313

This is a console-based animation written entirely in C. It does not use JavaScript, HTML, or CSS.

## Features
- Displays the LCS DP table as it is filled
- Highlights the active cell and matching characters
- Shows match/mismatch recurrence calculations
- Performs traceback and prints the LCS
- Uses the assignment's example sequences if entered: `ABCBDAB` and `BDCABA`

## Compile and run

### Windows (GCC / MinGW)
```bash
gcc lcs_animation.c -o lcs_animation
lcs_animation.exe
```

### Linux / macOS
```bash
gcc lcs_animation.c -o lcs_animation
./lcs_animation
```

Enter the two sequences when prompted. The console should support ANSI color codes for the highlights.

## GitHub
Profile: https://github.com/Sehajpreet1313

After uploading `lcs_animation.c` and this README to a repository, the source code will be available at:
https://github.com/Sehajpreet1313/lcs-dynamic-programming-animation
