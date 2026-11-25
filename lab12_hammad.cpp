template<typename T>
class set {
private:
    struct node {
        node<T>* l, *r, *p;
        T val;

        node(T x = T{}){
        	val = x;
        	l = r = p = nullptr;
		}
    };

    node* tmp;

    void insert(T x) {
        if (tmp->l == tmp && tmp->r == tmp && tmp->p == tmp) {
            node* y = new node(x);

            tmp->r = y;
            tmp->l = y;
            tmp->p = y;

            y->p = tmp;
            y->l = tmp;
            y->r = tmp;
        }
        else {
            node* ptr = tmp->p;
            node* back = tmp;
            bool go_l = false;

            while (ptr != tmp) {
                back = ptr;

                if (x < ptr->val) {
                    ptr = ptr->l;
                    go_l = true;
                }
                else {
                    ptr = ptr->r;
                    go_l = false;
                }
            }

            node* adi = new node(x);

            adi->p = back;
            adi->l = tmp;
            adi->r = tmp;

            if (go_l) {
                back->l = adi;
            }
            else {
                back->r = adi;
            }

            if (x > tmp->l->val) {
                tmp->l = adi;
            }

            if (x < tmp->r->val) {
                tmp->r = adi;
            }
        }
    }
    
    
    
    bool find(T x){
	    node* ptr = tmp->p;
//	    node* back = tmp;
//	    bool go_l = false;
	
	    while (ptr != tmp) 
		{
	        back = ptr;
			
			if(x == ptr->val)
				return true;
			
	        else if (x < ptr->val) 
			{
	            ptr = ptr->l;
//	            go_l = true;
	        }
	        else if(x > ptr->val)
			{
				
	            ptr = ptr->r;
//	            go_l = false;
	        }
	    }
	    
	    return false;
	}

public:
    set() {
        tmp = new node();
        tmp->l = tmp;
        tmp->r = tmp;
        tmp->p = tmp;
    }

    void add(T x) {
        insert(x);
    }
};
