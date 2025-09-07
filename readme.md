# <h1>Simple cpp "bruteforce" text</h1>

The text will "spin" until it reaches the correct character.

Note: On some less advances terminals this rapid printing then deleting character may look sloow, killing the illusion.

## Flags
-t ns      Specify the time that the program waits before changing a character.  
-n         If used most new characters will open a new line (exception is space and writemarks like , or !).  
-h         Prints the help that says almost exactly this.  


## How to build
clone the repo and run build.sh 
```
git clone --depth 1 https://github.com/oil653/bruteforce_print
cd ./bruteforce_print
./build.sh
```

or build manually
```
git clone --depth 1 https://github.com/oil653/bruteforce_print
cd ./bruteforce_print
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=/bin/g++ -G Ninja -S ./ -B ./build/
ninja -C build
cp ./build/bruteforce_print ./
```

