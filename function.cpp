#include <iostream>
#include <vector>
#include <stack>
#include <queue>
using namespace std;
typedef struct multitree
{
	char value;
	vector<struct multitree*> childs;//可变数组，用来储存数量不定的孩子节点的指针 
}multitreenode,*multitreeroot;
typedef struct binarytree
{
	char value;
	struct binarytree*lchild;
	struct binarytree*rchild;
}binarytreenode,*binarytreeroot;
void createtree(multitreenode*& node) {
    if (!node) return;
    cout << "请输入节点 " << node->value << " 的子节点个数: ";
    int num;
    cin >> num;
    if (num <= 0) return;
    for (int i = 0; i < num; i++) {
    	cout<<"请输入节点"<<node->value<<"第"<<i+1<<"个节点的值:"; //1偏移量，避免从零开始 
        char val;
        cin >> val;
        multitreenode* newNode = new multitreenode;
        newNode->value = val;
        node->childs.push_back(newNode);//将孩子节点的指针储存在当前节点的孩子数组中 
        createtree(newNode);//递归创建孩子节点的孩子 
    }
}
void initmultitree(multitreeroot& t) {
    cout << "请输入根节点值: ";
    char rootVal;
    cin >> rootVal;
    t = new multitreenode;
    t->value = rootVal;//创建根节点 
    t->childs.clear();//清空vector数组 
    createtree(t);//调用函数建树 
}
/* 
// 使用队列层次创建多叉树
void createTree(multitreeroot& root) {
    if (!root) return;
    queue<multitreeroot> q;//定义一个存储树节点指针的队列 
    q.push(root);//根节点入队 
    while (!q.empty()) {
        multitreenode* current = q.front();//提取队首节点并出队 
        q.pop();
        cout<<"请输入节点 "<<current->value<<"的子节点个数:";
        int num;
        cin >> num;
        if (num <= 0) continue;
        for (int i=0; i<num;i++) {
            cout << "请输入节点" << current->value << "第"<<i + 1<<"个节点的值: ";
            char val;
            cin>>val;
            multitreenode* newNode = new multitreenode;
            newNode->value=val;
            current->childs.push_back(newNode);//将新节点存储到current的孩子数组中 
            q.push(newNode);  // 新节点入队
        }
    }
}

// 初始化
void initmultitree(multitreeroot& t) {
    cout << "请输入根节点值: ";
    char rootVal;
    cin >> rootVal;
    t = new multitreenode;
    t->value = rootVal;//初始化根节点 
    t->childs.clear();
    createTree(t);
}*/
void changebinarytree(multitreeroot mt, binarytreenode* &bt) {
    if (!mt) {
        return;
    }
    // 创建对应的二叉树节点
    bt = new binarytreenode;
    bt->value = mt->value;
    bt->lchild =NULL;
    bt->rchild =NULL;
    if (!mt->childs.empty()) {//如果多叉树有孩子就创建相应的二叉树节点 
        // 递归转换第一个孩子作为左孩子
        changebinarytree(mt->childs[0], bt->lchild);
        // 将其他孩子作为左孩子的右兄弟
        binarytreenode* current = bt->lchild;//current记录二叉树当前节点的左孩子节点位置，mt->childs[i]指向节点的孩子，方便将他的兄弟转换为他的右孩子 
        for (int i = 1; i < mt->childs.size(); i++) {
            changebinarytree(mt->childs[i], current->rchild);//递归的去建立它的右子树 
            current = current->rchild;//每一个节点的右兄弟都是都是它的右孩子，循环的将他右兄弟变成右孩子，最后会形成一条右孩子链，current每一次都赋值为右孩子方便最后形成链 
        }
    }
}
void  preorderre(binarytreenode *bt){
	if(!bt) return ;
	cout<<bt->value<<' ';
	preorderre(bt->lchild);
	preorderre(bt->rchild);
}
void  inorderre(binarytreenode *bt){
	if(!bt) return ;
	inorderre(bt->lchild);
	cout<<bt->value<<' ';
	inorderre(bt->rchild);
}
void  postorderre(binarytreenode *bt){
	if(!bt) return ;
	postorderre(bt->lchild);
	postorderre(bt->rchild);
	cout<<bt->value<<' ';
}
void preordernonre(binarytreenode* bt) {
    if (bt == NULL) return; // 处理空树情况
    stack<binarytreenode*> s;//非递归模拟栈来遍历 
    binarytreenode* p = bt;//遍历树的指针 
    while (p!=NULL||!s.empty()) {
        // 沿左子树一直向下访问并压栈
        while (p!=NULL) {
            cout << p->value << " ";  // 先序访问当前节点
            s.push(p);               // 压栈以便后续访问右子树
            p = p->lchild;     // 移动到左孩子
        }
        
        // 当左子树访问完毕，弹出栈顶节点并处理其右子树
        if (!s.empty()) {
            p = s.top();  // 获取栈顶节点（最近访问过的节点的父节点）
            s.pop();            // 弹出栈顶
            p = p->rchild; // 转向右子树
        }
    }
    cout<<endl;
}
void inordernonre(binarytreenode* bt) {
    if (bt == NULL) return; // 处理空树情况
    stack<binarytreenode*> s;
    binarytreenode* p = bt; 
    while (p!=NULL||!s.empty()){
        while (p!=NULL) {
            s.push(p);               // 压栈以便后续访问右子树
            p = p->lchild;     // 移动到左孩子
        }
        // 当左子树访问完毕，弹出栈顶节点并处理其右子树
        if (!s.empty()) {
            p = s.top();  // 获取栈顶节点（最近访问过的节点的父节点）
            cout<<p->value<<' ';//中序访问节点 
            s.pop();            // 弹出栈顶
            p = p->rchild; // 转向右子树
        }
    }
    cout<<endl; 
}
void postordernonre(binarytreenode* bt) {
    if (bt == NULL) return;
    
    stack<binarytreenode*> s;
    binarytreenode* p = bt;
    binarytreenode* lastVisited = NULL; // 记录刚被访问的节点
    
    while (p != NULL || !s.empty()) {
        // 深入左子树，一路向左下将节点压栈
    	if(p!=NULL) {
            s.push(p);
            p = p->lchild;
        } 
        else {
            // 左子树到头，检查栈顶节点的右子树
            binarytreenode* topNode = s.top(); // 查看栈顶节点，先不弹出
            
            /* 关键判断：什么情况下可以访问栈顶节点？
               1. 它的右子树为空（没有右子树需要处理了）
               2. 它的右子树刚被访问过（意味着右子树已处理完毕）
               满足以上任一条件，就可以访问当前根节点了（都符合"左右根"顺序）
            */
            if (topNode->rchild != NULL && topNode->rchild != lastVisited) {
                // 右子树存在且未被访问，转向右子树继续处理
                p = topNode->rchild;
            } 
            else {
                // 可以访问当前节点了
                cout << topNode->value << " "; // 执行访问操作
                lastVisited = topNode; // 更新"最后访问节点"
                s.pop(); // 此时才将节点弹出栈
            }
        }
    }
    cout<<endl;
}
