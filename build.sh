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
compile=(gcc src/main.c src/token.c src/ast.c src/io.c src/libs/arena.c src/libs/sstr.c -o "$builddir/mylang")
if "${compile[@]}"; then
    echo "Code compiled to $builddir"
else
    printf '\033[0;31mCompilation failed! Check the errors above and confirm GCC is installed.\033[0m\n'
    exit 1
fi