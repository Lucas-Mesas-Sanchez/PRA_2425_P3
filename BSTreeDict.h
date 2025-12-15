#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include<ostream>
#include<stdexcept>

#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template<typename V>

class BSTreeDict : public Dict<V>{
	private:
		BSTree<TableEntry<V>>* tree;

	public:
		BSTreeDict(){
			tree = new BSTree<TableEntry<V>>();
		}

		~BSTreeDict(){
			delete tree;
		}

		friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
			out << *bs.tree;
			return out;
		}

		V operator[](std::string key){
			return search(key);
		}

		void insert(std::string key, V value) override{
			TableEntry<V> nuevo (key,value);
			tree->insert(nuevo);
		
		}

		V search(std::string key) override{
			TableEntry<V> buscado(key);
			return tree->search(buscado).valor;
		}

		V remove(std::string key) override{
			TableEntry<V> aux(key);
			TableEntry<V> removed = tree->search(aux);
			tree->remove(aux);
			return removed.valor;
			
		}

		int entries() override{
			return tree->size();
		}

};

#endif
