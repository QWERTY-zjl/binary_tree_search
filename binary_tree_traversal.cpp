#include "function.cpp"
int main(){
	multitreeroot mt;
	binarytreeroot bt;
	initmultitree(mt);
	changebinarytree(mt,bt);
	preorderre(bt);
	inorderre(bt);
	postorderre(bt);
	preordernonre(bt);
	inordernonre(bt);
	postordernonre(bt);
	return 0;
}
