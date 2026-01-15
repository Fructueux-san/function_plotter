# Function plotter 

Plot a mathematical expression 
We wil use tinyExpr (available on github)

### Compilation
Use this command

```bash
gcc -Wall -Wextra -g -o plot plot.c `sdl2-config --cflags --libs`
```

**Full command that include tinyExpr and direct execution after compilation : 
```bash
gcc -Wall -Wextra -g -o plot tinyexpr.c plot.c `sdl2-config --cflags --libs` -lm && ./plot "sin(x)"
```

**Usage**

`./plot <xstart> <xend> <ystart> <yend> <stepsize> <expression>`

**Some execution example**

```bash
./plot -12 12 -6 10 0.001 "0.2sin(10*x)*x^2"
./plot -12 12 -20 20 0.001 "x+3"
./plot -12 12 -20 20 0.001 "x^2-2*x+3"
./plot -12 12 -6 10 0.001 "0.2sin(3*x)*sqrt(x)"
./plot -12 12 -6 6 0.001 "0.5sin(3*x)*x"
./plot -12 12 -6 6 0.001 "0.5sin(3*x)*log(x)"
```
