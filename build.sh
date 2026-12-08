# Create build/ if not exists
builddir="build/"

if [ ! -d $builddir ] 
then 
    mkdir build/
    echo "Created build dir"
fi

echo "Compiling code..."
echo "Please confirm if you have GCC installed"
gcc src/main.c src/token.c src/arena.c -o build/mylang
echo "Code compiled sucessfully, or is it?"