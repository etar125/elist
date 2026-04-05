echo "==== list1 ===="
#valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all -s ./elprint list1
./elprint list1
echo "==== list2 ===="
#valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all -s ./elprint list2
./elprint list2
