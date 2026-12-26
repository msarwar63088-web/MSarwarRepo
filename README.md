
# Practical Task 01: List vs Set Lookup

Searches 1,000 values among 1,000,000 random integers.

## Run
    g++ lookup.cpp -o lookup
    .\lookup.exe

## Results
| Method | Big-O | Build (s) | Search (s) | Found |
|---|---|---|---|---|
| Array (linear) | O(n) | 0.0000 | 7.755772 | 1000 |
| unordered_set | O(1) average | 1.0698 | 0.000483 | 1000 |
| Sorted + binary | O(log n) | 0.8482 | 0.001344 | 1000 |

![Results](results.png)

## Conclusion
Linear search is slowest because it checks elements one by one.
unordered_set is fastest because it uses hashing.
Binary search halves the range each step, but needs sorted data.