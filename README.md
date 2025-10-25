# Floating-Point Overflow Checker

## Team Members
- Sanskriti Poudel

## How to Compile
```bash
g++ -o fp_overflow_checker fp_overflow_checker.cpp
```

## How to Run
```bash
./fp_overflow_checker <loop_bound> <loop_counter>
```

Both arguments must be positive floating-point values.

### Examples
```bash
./fp_overflow_checker 1e+08 1.0
./fp_overflow_checker 1e+05 2.0
./fp_overflow_checker 1.4567 3.14
```
