# What is a Header Guard?

```h
#ifndef MATH_FUNCTIONS_H
#define MATH_FUNCTIONS_H

// Function declarations
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);

#endif // MATH_FUNCTIONS_H
```

That’s a **header guard** pattern. It prevents multiple inclusions of the same header file during compilation.

Explanation:

* `#ifndef MATH_FUNCTIONS_H` — checks if `MATH_FUNCTIONS_H` isn’t defined yet.
* `#define MATH_FUNCTIONS_H` — defines it so subsequent includes skip the file.
* Function declarations follow.
* `#endif` — closes the guard.

Without it, including the same header in multiple `.cpp` files could cause **redefinition errors** during compilation.
