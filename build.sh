# Create build/ if not exists
builddir="build/"
if [ ! -d $builddir ] 
then 
    mkdir build/
    echo "Created build directory"
fi

# Empty build/ directory
cd $builddir
rm -rf -- *
cd ..

# Try compiling the code, if not, exit
compile=(gcc src/main.c src/compiler/*.c src/utils/*.c src/libs/*.h -o "$builddir/cacto")
if "${compile[@]}"; then
    echo "Code compiled to $builddir"
else
    printf '\033[0;31mCompilation failed! Check the errors above and confirm gcc is installed.\033[0m\n'
    exit 1
fi