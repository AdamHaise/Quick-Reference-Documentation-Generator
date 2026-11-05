# Quick-Reference-Documentation-Generator
Creates basic documentation for project source files that allows for quick function lookup.

### Format Guide
Example Code:
```
/*
    Explanation: Adds two ints

    Arguments:
        (x) --> first int
        (y) --> second int

    Return:
        Success --> x + y
        Error	--> -1

    Note: Should only be used to get a possitive sum
*/
int add(int x, int y) {
    int sum = x + y;

    if(sum < 0) {
        return -1;
    }

    return sum;
}
```
