# Goals
The program should take in a file, or input from the user via stdin, and output it to stdout. 
The program should take in a file(s), and output the newline count, word count overall, and byte count, followed by the file name. if no file given, then should read stdin until EOF, at which it then outputs the same info, but no filename.

# Inputs
Takes a filename(s) or stdin.

# Outputs
Output the newline count + word count + byte count + filename (if given)

# Core Data structures
file descriptor
argv[]


# Smallest Working version
Takes in a file name, and calculates all the info before outputting it.

# core functions
read_files()
read_stdin()

# Failure Cases
Empty output, empty input
