# build.sh
# Create an empty dire
#

builddir="build/"

if [ ! -d $builddir ] 
then 
    mkdir build/
    echo "Created build dir"
fi

gcc src/main.c src/token.c -o build/mylang