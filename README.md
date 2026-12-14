команды проверки 
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/apps/search --docs data/pets.csv data/pets.json data/pets.xlsx --query "cat milk" --top 2