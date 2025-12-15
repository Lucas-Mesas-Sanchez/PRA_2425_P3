HashTable: HashTable.h ListLinked.h TableEntry.h Dict.h
	g++ -c HashTable.h ListLinked.h TableEntry.h Dict.h
testHashTable: HashTable.h ListLinked.h TableEntry.h Dict.h testHashTable.cpp
	g++ HashTable.h ListLinked.h TableEntry.h Dict.h testHashTable.cpp -o testHashTable
testBSTree: BSTree.h BSNode.h testBSTree.cpp
	g++ -o testBSTree BSTree.h BSNode.h testBSTree.cpp
testBSTreeDict: BSTreeDict.h BSTree.h BSNode.h Dict.h TableEntry.h testBSTreeDict.cpp
	g++ -o testBSTreeDict BSTreeDict.h BSTree.h BSNode.h Dict.h TableEntry.h testBSTreeDict.cpp	
clean:
	rm -rf *.o *.gch	
