# PreprocUWU

The "Preprocessing Universal Word Understander" (PreprocUWU) is a somewhat random assortment of helper functions used to parse and expand a arbitrary text file with instructions written in comment blocks.

It started as the attempt to make a small library to help parse XML and VHDL file presets to be used in a code generator. It then evolved into a small parser that can either be used standalone or be included into another project.

## 🔁 Loops

Loops can be used to replicate a specific section of text a specified amount of times. They are defined by a opening statement (`<!--!LOOP_$it_FOR_x_TO_y_START!-->`) and a closing statement (`<!--!LOOP_END!-->`).

Each loop can be assigned a iterator (`it`) that can be referenced and replaced in the loop by prefixing the name with a `$`-symbol. If no iterator is specified, a default iterator `i` is assigned.

For Example:

```xml
<!--!LOOP_$n_FOR_0_TO_2_START!-->
loop$n
<!--!LOOP_END!-->
```

will produce:

```xml
loop0
loop1
loop2
```

> [!note]
> Loops can be nested infinitely, but your computer will complain.

## 🧮 Math expression

Math expressions are enclosed in `&`-symbols and are evaluated after all loops are run. By default all numbers are interpreted as floating point numbers and printed as such.

For example: `&1+1&` will be replaced with `2.000000000`.

The Result can also be formatted by adding a printf-like formatting in front of the expression.

For example: `(%.2f)&1+1&` will be replaced with `2.00`.

Similar to the loops, loop variables and constants can be inserted by prefixing them with a `$`-symbol.

For example: `(%.2f)&2*$pi&` will be replaced with `6.28`.

More complex operations are also supported in the form of functions. Functions, in this context, are keywords followed by a number

For example: `(%i)&cos$pi&` or `(%i)&cos($pi)&` will be replaced with `-1`.

> [!NOTE]
> Negative numbers should always be enclosed in brackets. This is done to ensure the number is treated as a negative number and not a subtraction operation with a positive number.
>
> For example: `(-1)*(-1)` will evaluate to `1` while `-1*-1` will result in a expression error.
>
> Rule of thumb: Everything is better as a wrap!

### ➗ Supported operands

|OP|Name|Note|
|---|---|---|
|+|Addition||
|-|Subtraction||
|*|Multiplication||
|%|Modulo|will force cast both operands to integers|
|/|Division|division by zero will throw an error, but execution will continue|
|^|Power||

|Function|Name|Note|
|---|---|---|
|sqrt|Square root||
|sin|Sine||
|cos|Cosine||
|tan|Tangent||

|Constants|Name|Note|
|---|---|---|
|$pi|Pi|3.1415...|

|Formatting|Name|Note|
|---|---|---|
|%i|integer||
|%.xf|float|x represents the number of decimal places|
|%.xh|hexadecimal|x represents the number places generated|

## 🖥️ Run

Use `make clean run` to clean, build and execute the script with the example file.

The target file can be changed in the `Makefile` by editing the `INPUT_FILE` variable.
