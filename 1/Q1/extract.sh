#! /bin/bash
# Bozhan Liang 23209715

# Function to print an error message to stderr and exit
error() {
    echo "$@" >&2
    exit 1
}

# Check whether the number of arguments is correct
if [ $# -ne 2 ]; then
    error "Usage: $0 <filename> <directory>"
fi

# Check whether the file exists
if [ ! -e "$1" ]; then
    error "$1 does not exist"
fi

# Check whether the second argument is empty
if [ -z "$2" ]; then
    error "Directory name is empty"
fi

# Check whether the directory exists
if [ ! -d "$2" ]; then
    # If the directory does not exist, create it
    if ! mkdir -p "$2"; then
        # If the return value is not 0, there must be an error
        error "Failed to create directory $2"
    fi
fi

# Extract the lines containing "special" from the file and append them to special.txt

# Not using `grep "special" "$1" >>"$2/special.txt"` because command `./extract.sh ./special.txt ./`
# will fail with "grep: ./special.txt: input file is also the output"
data=$(cat "$1")
echo "$data" | grep "special" >>"$2/special.txt"
# grep returns 1 if no lines were selected, which is not an error
# grep returns 2 if an error occurred
if [ $? -eq 2 ]; then
    error "Failed to extract special.txt"
fi

echo "Files extracted successfully"
