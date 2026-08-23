file=$1
[ "X${file}" == "X" ] && file="test"

g++ -Wall -std=c++11 -c ${file}.cpp -o ${file}.o && g++ -Wall -lpthread -o ${file}.exe ${file}.o && chmod +x ${file}.exe
