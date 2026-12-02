#include <iostream>
using namespace std;

template<typename T>
class set
{
private:



	struct node
	{
		T val;
		node* left, * right, * parent;
		node(node* h) : val(), left(h), right(h), parent(h) {}
	};

	node* root;
	node* head;
	int n;

	bool search_r(const T& v, node* ptr) const
	{
		if (ptr == head)
			return false;
		if (v < ptr->val)
			return search_r(v, ptr->left);
		if (ptr->val < v)
			return search_r(v, ptr->right);
		return true;
	}

	void inorder(node* r) const
	{
		if (r == head)
			return;
		inorder(r->left);
		cout << r->val << " ";
		inorder(r->right);
	}


public:

    class iterator{

    private:
		node* ptr;
		node* head;
		friend class set;

    public:
        iterator(node* p = nullptr, node* h = nullptr) : ptr(p), head(h) {}


		iterator& operator++()
		{
			if (ptr == head)
				return *this;

			if (ptr->right != head)
			{
				ptr = ptr->right;
				while (ptr->left != head)
					ptr = ptr->left;
			}
			else
			{
				node* p = ptr->parent;
				while (p != head && ptr == p->right)
				{
					ptr = p;
					p = p->parent;
				}
				ptr = p;
			}
			return *this;
		}

    };

	void display() const
	{
		inorder(root);
	}


	set()
	{
		head = new node(nullptr);
		head->parent = head->left = head->right = head;
		root = head;
		n = 0;
	}

	iterator begin() const
	{
		return iterator(head->left, head);
	}


	bool insert(const T& v)
	{
		if (root == head)
		{
			node* temp = new node(head);
			temp->val = v;
			head->parent = head->left = head->right = temp;
			root = temp;
			++n;
			return true;
		}

		node* ptr = root;
		while (true)
		{
			if (v < ptr->val)
			{
				if (ptr->left != head)
					ptr = ptr->left;
				else
				{
					node* temp = new node(head);
					temp->val = v;
					ptr->left = temp;
					temp->parent = ptr;
					if (v < head->left->val)
						head->left = temp;
					++n;
					return true;
				}
			}
			else if (ptr->val < v)
			{
				if (ptr->right != head)
					ptr = ptr->right;
				else
				{
					node* temp = new node(head);
					temp->val = v;
					ptr->right = temp;
					temp->parent = ptr;
					if (head->right->val < v)
						head->right = temp;
					++n;
					return true;
				}
			}
			else
			{
				return false; 
			}
		}
	}

	bool search(const T& v) const
	{
		return search_r(v, root);
	}

	int size() const
	{
		return n;
	}

    iterator erase( iterator pos ){
        node *ptr = pos.ptr;
        node*res;
        // case 1 leaf node 
        if(ptr->left == head && ptr->right == head)
            {
                node *tmp = ptr;
                if(ptr->parent->left == ptr)
                {
                    ptr->parent->left = head;
                    res = head;
                }
                else
                {
                    ptr->parent->right = head;
                    res = head;
                }

                delete tmp;

            }

        // case 2 : 1 child 
        else if(ptr->left != head && ptr->right == head)
        {
                node *tmp = ptr;
                if(ptr->parent->left == ptr)
                {
                    ptr->parent->left = ptr->left;
                    
                }
                else
                {
                    ptr->parent->right = ptr->left;
                }
                res = ptr->left;
                delete tmp;
        }


        else if(ptr->left == head && ptr->right != head)
        {
                node *tmp = ptr;
                if(ptr->parent->left == ptr)
                {
                    ptr->parent->left = ptr->right;
                }
                else
                {
                    ptr->parent->right = ptr->right;
                }
                res = ptr->right;
                delete tmp;
        }


        // case 3 : 2 children
        else if(ptr->left != head && ptr->right != head)
        {
            node *to_delete = ptr;
            node *tmp = ptr;
            tmp = ptr->right;
            while(tmp->left != head)
            {
                tmp = tmp->left;
            }
            

            tmp->parent->right = tmp->right;
            if(ptr->parent->right == ptr)
            {
                res = tmp;
                ptr->parent->right = tmp;
                tmp->right = to_delete->right;
                tmp->left = to_delete->left;
                delete to_delete;
            }

            else if(ptr->parent->left == ptr)
            {
                res = tmp;
                ptr->parent->right = tmp;
                tmp->right = to_delete->right;
                tmp->left = to_delete->left;
                delete to_delete;
            }


        }

        pos.ptr = res ;
        return pos;
        

    }



    void op_assign(node* r, set& other) 
    {
        if (r == head)
            return;
        inorder(r->left);
        other.insert(r->val);
        inorder(r->right);
    }
    

    set& operator=( set& other)
     {
        op_assign(root,other);
        return other;
     }


};





int main()
{
	set<int> obj;
	obj.insert(5);
	obj.insert(2);
	obj.insert(3);
	obj.insert(7);

    auto e = obj.begin();
    ++e;
    // ++e;
    auto f = obj.erase(e);
    obj.display();
    std::cout<<'\n';
    set<int> x=obj;
    // x= obj;
    x.display();

}
