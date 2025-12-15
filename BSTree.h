#ifndef BSTREE_H
#define BSTREE_H

#include "BSNode.h"
#include <ostream>
#include <stdexcept>

template<typename T>
class BSTree{
	private:
		int nelem;
		BSNode<T> *root;

		BSNode<T>* search(BSNode<T> *actual, T element) const{
			
			if (actual == nullptr) {
				throw std::runtime_error("Elemento no encontrado");
			}
			if (actual->elem < element) return search(actual->right,element);
			if (actual->elem > element) return search(actual->left,element);
			
		       	return actual;	
		}

		BSNode<T>* insert(BSNode<T>* actual, T element){
			if (actual ==nullptr) {nelem++;return new BSNode<T>(element);}
			if (actual->elem == element){
				throw std::runtime_error("Elemento ya existente en el arbol");
			}
			if (actual->elem < element) actual->right = insert(actual->right,element);
			else  actual->left = insert(actual->left,element);
			
			return actual;
		}

		void print_inorden(std::ostream &out,BSNode<T>* actual) const{
			if (actual != nullptr){
				print_inorden(out,actual->left);out<<" ";
				out<<actual->elem<<" ";
				print_inorden(out,actual->right);out<<" ";
			}
			
		}
		
		BSNode<T>* remove(BSNode<T> *actual,T element){
		
			if(actual == nullptr){
			
				throw std::runtime_error("No existe el elemento");
			}
			BSNode<T>* aux;
			if(actual->elem < element) {
				actual->right =  remove(actual->right,element);
				return actual;
			}
			else if(actual->elem > element) {
				actual->left =  remove(actual->left,element);
				return actual;
			}
			else if ((actual->right != nullptr) && (actual->left !=nullptr)){
				actual->elem = max(actual->left);
				actual->left = remove_max(actual->left);
				return actual;

			}
			else {
				if(actual->left == nullptr){
					 aux = actual->right;


				}
				else if (actual->right == nullptr){
					aux = actual->left;

				}
				else{
					aux = nullptr;
				}
			}
			nelem--;
			delete actual;
			return aux;
		}

		void delete_cascade(BSNode<T>* actual){
		
			if (actual != nullptr){
				delete_cascade(actual->left);
				delete_cascade(actual->right);
				delete actual;
				
			}
		}

		T max(BSNode<T>* actual) const {
			if(actual->right != nullptr){
			 return max(actual->right);
			}
			return actual->elem;
		}

		BSNode<T>* remove_max(BSNode<T>* actual) {
			if(actual->right == nullptr) {
				BSNode<T>* left= actual->left;
				delete actual;
				nelem--;
				return left;
			}
			else {
				actual->right = remove_max(actual->right);
				return actual;
			}
		
		}
	public:
		BSTree(){
			
			nelem = 0;
			root = nullptr;
		}

		int size () const{
			
			return nelem;
		}
//Metodos de busqueda
		T search(T element) const{
			
			return search(root,element)->elem;
		}

		T operator[](T element){
			
			return search(element);
		}
//Metodos de Insercion
		void insert(T element){

			root = insert(root,element);
		}

//Metodos de escritura
		
		friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst){
			out <<"[";
			bst.print_inorden(out,bst.root); 
			out<<"]"<< std::endl;
			return out;
		}
		
//Metodos de eliminacion
		

		void remove(T element){
		
			root = remove(root,element);
		}
//Metodo destructor
		~BSTree(){
		
		delete_cascade(root);

		}
};

#endif

