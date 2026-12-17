# Quick-Reference-Documentation-Generator
Creates basic documentation for project files that allows for quick function lookup in linux.

Important:
- Currently only works with c source and header files

### Required Programs
- gcc
- GNU Make

### How to build
Run the following command to compile the release build.
```
sudo make release
```
Note: 
- reason for sudo
    - cleans previous build in the /usr/local/bin directory
    - builds the qrdg program binary to the /usr/local/bin directory

To list all make options run the following.
```
make help
```

### Format Guide For File Comments
Note:
- You don't need to include all sections in the comment block.
    - For example: you can just have a Explanation section.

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

/*
 * Explanation: Just another basic example
*/
void test(void* ptr) {
    /*
     * the tab ('\t') prevents this from being read in the program
    */
}
```

### Usage
1) Change directory to the root of the project.

2) Then run the program binary

Example run:
```
cd path/to/project-root
```
```
qrdg
```

### Expected Output
- The terminal output lists all files that are processed and is followed by the number of files that were processed.
- In the directory at which you ran the program there will be a newly created directory thats called "Quick-Reference-Documentation".
    - Within that newly created directory there will be "Full_Doc.txt" and "Quick_Doc.txt" files.

### Possible Future Idea(s)
- Allowing the ability to add new language support by making an editable config file that is parsed every time the program runs.
    - The config file would need to contain a languages file extentions and multi line comment syntax info.
