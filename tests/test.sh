echo "-=-=-=-=-=-=-=-"
echo "    ELPRINT"
echo "-=-=-=-=-=-=-=-"

echo "==== list1 ===="
#valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all -s ./elprint list1
./elprint list1
echo "==== list2 ===="
#valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all -s ./elprint list2
./elprint list2

echo "-=-=-=-=-=-=-=-"
echo "    ELWRITE"
echo "-=-=-=-=-=-=-=-"

echo "==== list1 ===="
#valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all -s ./elprint list1
./elwrite_test list1
echo "==== list2 ===="
#valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all -s ./elprint list2
./elwrite_test list2
