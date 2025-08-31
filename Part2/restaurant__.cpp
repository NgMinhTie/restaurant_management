
#include "main.h"

int MAXSIZE = 0;

class JJK_RESTAURANT_OPERATIONS;
class RESTAURANT_Gojo;
class RESTAURANT_Sukuna;
class HuffTree_AVL;

//* nhà hàng của sư phụ GOJO
class RESTAURANT_Gojo
{

    // TODO: implement
    class Tree_BST;

private:
    //* cứ hiểu mỗi phần tử areaTable là các khu ăn trong đó sẽ có 1 nhân viên quản lí thêm vào và xóa ra chủ không cần quản lí mấy này
    vector<Tree_BST> areaTable;

public:
    RESTAURANT_Gojo() : areaTable(MAXSIZE + 1) {}
    void insertAreaTable(int result)
    {
        //* khách mới vô thích chọn khu có ID = result % MAXSIZE + 1 dắt nó tới chỗ đó rồi nén vô cho nhân viên khu đó xử lí
        int ID = result % MAXSIZE + 1;
        areaTable[ID].insert(result);
    }

    void remove_KOKUSEN()
    {
       

        for (int i = 1; i < MAXSIZE + 1; i++)
            areaTable[i].remove();

        
    }

    void print_LIMITLESS(int number)
    {
        //* tới khu number kêu nhân viên liệt kê tất cả khách hàng ra
        if (number <= 0 || number > MAXSIZE)
            return; //! quá kí tự
        areaTable[number].print();
    }

private:
    //* Tree_BST giống như các nhân viên
    class Tree_BST
    {
        class Node;

    private:
        Node *root;           //! cây của khách hàng vị trí khách hàng
        queue<int> queueTime; //! thời gian khách hàng đến có thể hiểu như là sổ ghi thông tin khách hàng
    public:
        Tree_BST() : root(nullptr) {}
        ~Tree_BST()
        {
            while (!queueTime.empty())
            {
                int temp = queueTime.front();        //! tìm khách hàng đầu tiên được lưu trong sổ và lấy được vị trí nó rồi
                queueTime.pop();                     //! xóa nó khỏi sổ
                root = remove_recursive(root, temp); //! tới chỗ nó cho nó cút khỏi nhà hàng
            }
        }
        int size()
        {
            return queueTime.size();
        }

        //^hàm thêm ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        //* nhân viên được chủ giao cho bố trí khách hàng có result
        Node *insertNodeIntoRoot(Node *root, int result)
        {
            // TODO TODO TODO  TODO TODO TODO
            // Điều kiện dừng
            if (root == NULL)
            {
                return new Node(result);
                COUNTDELETE++;
            }
            // Khi temo->result < root->result => Di chuyen sang left
            if (result < root->result)
            {
                root->left = insertNodeIntoRoot(root->left, result);
            }

            // Khi nguoc lai
            else if (result >= root->result)
            {
                root->right = insertNodeIntoRoot(root->right, result);
            }
            return root;
        }
        void insert(int result)
        {
            queueTime.push(result);
            if (root == NULL)
                {
                    root = new Node(result);
                    COUNTDELETE++;
                }
            else
                root = insertNodeIntoRoot(root, result);
        }
        //^ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

        //^hàm xóa ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        //* nhân viên sẽ tới tận nơi đuổi cổ khách hàng gián điệp ra khỏi nhà hàng với result là khách hàng gián điệp
        Node *findLargestNodeInLeft(Node *node)
        {
            while (node->left != NULL)
                node = node->left;
            return node;
        }

        Node *remove_recursive(Node *node, int result)
        {
            if (node == NULL)
                return NULL;
            if (node->result > result)
            {
                node->left = remove_recursive(node->left, result);
            }
            else if (node->result < result)
            {
                node->right = remove_recursive(node->right, result);
            }

            else if (node->result == result)
            {
                Node *deleteNode = node;
                // Neu la node lá
                if (node->right == NULL && node->left == NULL)
                {
                    node = NULL;
                }
                // Nếu không là node lá
                else if (node->left == NULL)
                {
                    node = node->right;
                }
                else if (node->right == NULL)
                {
                    node = node->left;
                }
                else
                {
                    // Tìm node trái nhất của cây con trái => phải cùng
                    Node *temp = findLargestNodeInLeft(node->right);
                    swap(temp->result, node->result);
                    node->right = remove_recursive(node->right, result);
                    return node;
                }

                delete deleteNode;
                COUNTDELETE--;
            }
            return node;
        }
        int CountNode(Node *node)
        {
            return node == NULL ? 0 : 1 + CountNode(node->left) + CountNode(node->right);
        }
        unsigned long long Pascal(int x, int n)
        {
            // x la so cot => j
            // n la so hang => i
            std::vector<std::vector<unsigned long long>> matrix(n + 1, std::vector<unsigned long long>(x + 1, 0));
            int result = 0;
            for (int i = 0; i <= n; i++)
            {
                for (int j = 0; j <= std::min(i, x); j++)
                {
                    if (j == i || j == 0)
                    {
                        matrix[i][j] = 1;
                    }
                    else
                    {
                        matrix[i][j] = matrix[i - 1][j - 1] + matrix[i - 1][j];
                    }
                }
            }

            return matrix[n][x];
        }
        unsigned long long permutationFormula(int x, int n)
        {
            /*
            //! TODO TÍNH C(n,x)= x!(n-x)!/n! công thức chỉnh hợp
            //x là size(left), y là size(right)
            */
            return Pascal(x, x + n)%MAXSIZE;
        }
        unsigned long long DFS(Node *node)
        {
            if (node == nullptr)
            {
                return 1;
            }

            unsigned long long leftResult = DFS(node->left);
            unsigned long long rightResult = DFS(node->right);
            unsigned long long result = permutationFormula(CountNode(node->left), CountNode(node->right));

            return ((result%MAXSIZE) * (leftResult%MAXSIZE) * (rightResult%MAXSIZE)) ;
        }
        Node *postOrder(Node *root)
        {
            if (root == nullptr)
                return NULL;

            //* bước 2: tìm cây con bên trái
            root->left = postOrder(root->left);

            //* bước 3: tìm cây con bên phải
            root->right = postOrder(root->right);
            return root;
        }
        //* nhân viên sẽ liệt kê ra các khách hàng gián điệp để dễ dàng đuổi
        void remove()
        {

            if (queueTime.empty())
                return;

            unsigned long long number = DFS(root) % MAXSIZE;

            //! BỎ hết khối luôn

            while (number != 0 && !queueTime.empty())
            {
                int temp = queueTime.front();
                queueTime.pop();
                root = remove_recursive(root, temp);
                number--;
            }
        }
        //^ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        //^ test case thôi nộp bài thì xóa đi nha --------------------------------------------------------------------
        //^ test case thôi nộp bài thì xóa đi nha --------------------------------------------------------------------
        
        void print_recursive(Node *node)
        {
            if (node != NULL)
            {
                print_recursive(node->left);
                solution << node->result << "\n";
                print_recursive(node->right);
            }
        }
        void print() { print_recursive(root); }
        //^ ----------------------------------------------------------------------------------------------------------
        //^ ----------------------------------------------------------------------------------------------------------
        //^hàm in ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        //* hàm này theo trung thứ tự (in-order) thôi không gì khó hết
        
        //^ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    private:
        class Node
        {
        private:
            int result;
            Node *left;
            Node *right;
            friend class Tree_BST;

        public:
            Node(int result) : result(result), left(NULL), right(NULL) {}
        };

        
    };
};

//* nhà hàng su cờ na
class RESTAURANT_Sukuna
{
    // TODO: implement
    // TODO: implement
    class Node;

private:
    vector<Node *> areaTable; //! nơi lưu trữ các khu vực
    list<Node *> LRU;         //!  Least Recently Used này là cơ chế khu vực nào có khác vào nhà hàng lâu nhất
private:
    //* hàm gợi ý của anh thôi dùng hay không thì tùy các bạn nha -> nên suy nghĩ khác
    bool Compere(int index1, int index2)
    {
        if (areaTable[index1]->size() > areaTable[index2]->size())
            return true;
        else if (areaTable[index2]->size() > areaTable[index1]->size())
        {
            return false;
        }
        else
        {
            int Left = 0;
            int Right = 0;

            for (Node *left : LRU)
            {
                if (left->ID == areaTable[index1]->ID)
                    break;
                Left += 1;
            }
            for (Node *right : LRU)
            {
                if (right->ID == areaTable[index2]->ID)
                    break;
                Right += 1;
            }

            if (Left < Right)
                return false;
            else
                return true;
        }
        return true;
    }
    void ReHeap_down(int index)
    {
        int indexLeft = 2 * index + 1;
        int indexRight = 2 * index + 2;
        int temp = index;

        if (index >= areaTable.size() || indexLeft >= areaTable.size() || areaTable.size() <= 1)
            return;

        if (areaTable[index]->size() >= areaTable[indexLeft]->size() && indexLeft == areaTable.size() - 1)
        {
            if (areaTable[index]->size() > areaTable[indexLeft]->size())
            {
                swap(areaTable[index], areaTable[indexLeft]);
                ReHeap_down(indexLeft);
            }
            else if (areaTable[index]->size() == areaTable[indexLeft]->size())
            {
                if (Compere(indexLeft, index))
                {
                    swap(areaTable[index], areaTable[indexLeft]);
                    ReHeap_down(indexLeft);
                }
            }
        }
        if (indexLeft == areaTable.size() - 1)
            return;

        // Nếu node hiện tại khác với node gốc (cha) thì đổi chỗ và tiếp tục đệ quy ReHeap_down với node con được chọn

        if (areaTable[index]->size() == areaTable[indexLeft]->size() && areaTable[index]->size() == areaTable[indexRight]->size())
        {
            if (Compere(indexLeft, index) && Compere(indexLeft, indexRight))
            {
                swap(areaTable[index], areaTable[indexLeft]);
                ReHeap_down(indexLeft);
            }
            else if (Compere(indexRight, index) && Compere(indexRight, indexLeft))
            {
                swap(areaTable[index], areaTable[indexRight]);
                ReHeap_down(indexRight);
            }
        }
        else if (areaTable[index]->size() > areaTable[indexLeft]->size() && areaTable[index]->size() <= areaTable[indexRight]->size())
        {

            swap(areaTable[index], areaTable[indexLeft]);
            ReHeap_down(indexLeft);
        }
        else if (areaTable[index]->size() > areaTable[indexRight]->size() && areaTable[index]->size() <= areaTable[indexLeft]->size())
        {
            swap(areaTable[index], areaTable[indexRight]);
            ReHeap_down(indexRight);
        }
        else if (areaTable[index]->size() > areaTable[indexRight]->size() && areaTable[index]->size() > areaTable[indexLeft]->size())
        {
            if (areaTable[indexLeft]->size() == areaTable[indexRight]->size())
            {
                if (Compere(indexLeft, indexRight))
                {
                    swap(areaTable[index], areaTable[indexLeft]);
                    ReHeap_down(indexLeft);
                }
                else
                {
                    swap(areaTable[index], areaTable[indexRight]);
                    ReHeap_down(indexRight);
                }
            }
            else
            {
                if (Compere(indexLeft, indexRight))
                {
                    swap(areaTable[index], areaTable[indexRight]);
                    ReHeap_down(indexRight);
                }
                else
                {
                    swap(areaTable[index], areaTable[indexLeft]);
                    ReHeap_down(indexLeft);
                }
            }
        }
        else if (areaTable[index]->size() == areaTable[indexLeft]->size() && areaTable[index]->size() < areaTable[indexRight]->size())
        {
            if (Compere(indexLeft, index))
            {
                swap(areaTable[indexLeft], areaTable[index]);
                ReHeap_down(indexLeft);
            }
        }
        else if (areaTable[index]->size() == areaTable[indexRight]->size() && areaTable[index]->size() < areaTable[indexLeft]->size())
        {
            if (Compere(indexRight, index))
            {
                swap(areaTable[indexRight], areaTable[index]);
                ReHeap_down(indexRight);
            }
        }
    }
    void swapList(int index1, int index2)
    {
        // cout << "index 0 " << areaTable[0]->ID << endl;
        // cout << "index 1 " << areaTable[1]->ID << endl;
        Node *temp = areaTable[index1];
        areaTable[index1] = areaTable[index2];
        areaTable[index2] = temp;

        // cout << "index 0 " << areaTable[0]->ID << endl;
        // cout << "index 1 " << areaTable[1]->ID << endl;
    }
    void ReHeap_up(int index)
    {
        // TODO: với giá trị xét là areaTable[index].size()
        // TODO: này là min heap nên areaTable[index].size() nào bé hơn thì ở trên
        // TODO: nếu 2 thằng bằng nhau thì chọn ra khu nào có khác vào gần nhất
        // TODO: này xử lí tương tự reheap_down
        int indexParent = (index - 1) / 2;
        if (index == 0 || areaTable[indexParent]->size() < areaTable[index]->size())
            return;
        if (areaTable[indexParent]->size() >= areaTable[index]->size())
        {
            if (areaTable[indexParent]->size() == areaTable[index]->size())
            {
                if (!Compere(indexParent, index))
                {
                    swap(areaTable[indexParent], areaTable[index]);
                    ReHeap_up(indexParent);
                }
            }
            else
            {
                swap(areaTable[indexParent], areaTable[index]);
                ReHeap_up(indexParent);
            }
        }
    }

    //* nếu node chưa tồn tại trong LRU thì thêm vô nếu tồn tại thì dịch nó lên đầu danh sách

    void moveTop(Node *node)
    {
        // TODO: BƯỚC 1 Tìm vị trí của node trong danh sách

        for (std::list<Node *>::iterator it = LRU.begin(); it != LRU.end(); ++it)
        {
            if ((*it)->ID == node->ID)
            {

                LRU.erase(it);
                break;
            }
        }

        // TODO: BƯỚC 2 nếu nó tồn tại thì dịch nó lên đầu danh sách, nếu không thì insert ở đầu danh sách
        LRU.push_front(node);
    }

    //* xóa một node ra khỏi danh sách liên kết không gần gọi delete nha vì đã dùng bên dưới hàm xóa
    void removeNode(Node *node)
    {

        for (std::list<Node *>::iterator it = LRU.begin(); it != LRU.end(); ++it)
        {
            if ((*it)->ID == node->ID)
            {

                LRU.erase(it);
                return;
            }
        }

        return;
    }

public:
    RESTAURANT_Sukuna() {}
    ~RESTAURANT_Sukuna()
    {
        for (int i = 0; i < areaTable.size(); i++)
        {
            delete areaTable[i];
            COUNTDELETE--;
        }
    }
    void insertAreaTable(int result)
    {

        int ID = result % MAXSIZE + 1;
        //*bước 1: kiểm tra xem heap có đang quản lí khu ID hay không nếu chưa quản lí thì phải thêm ở bước sau
        int index = -1;
        // TODO TODO TODO TODO TODO bước 1
        for (int i = 0; i < areaTable.size(); i++)
        {
            if (areaTable[i]->ID == ID)
            {
                index = i;
                break;
            }
        }
        // static int number11 = 0;
        //*bước 2: xem thử có khu này trong heap chưa để thêm vô
        if (index == -1)
        {
            // cout << 1 << endl;
            // if(areaTable.size()!=0)cout << "Before ReHeap_Up " << areaTable[0]->ID << endl;
            areaTable.push_back(new Node(ID));
            COUNTDELETE++;
            index = areaTable.size() - 1;
            areaTable[index]->insert(result);
            this->moveTop(areaTable[index]);
            this->ReHeap_up(index);
            // cout << number11 << endl;
            // cout << "After ReHeap_Up " << areaTable[0]->ID << endl;
            // number11 += 1;
        }
        //*bước 3: thêm khách hàng mới vào khu khách hàng muốn thêm vào và tiến hàn reheap down bàn này xuống vì có số khách đông hơn
        else
        {
            // cout << 2 << endl;
            // cout << 1 << endl;
            // cout << number11 << endl;
            // cout << "ID" << LRU.front()->ID << endl;
            // number11 += 1;
            // cout << LRU.front()->ID << endl;
            areaTable[index]->insert(result);
            this->moveTop(areaTable[index]);
            this->ReHeap_down(index);
            // cout << 2 << endl;
        }
    }

    void remove_KEITEIKEN(int number)
    {

        if (areaTable.size() <= 0)
            return;

        

        //* TẠO ra heap mới sao chép từ heap cũ
        vector<Node *> areaTableNew(areaTable.begin(), areaTable.end());
        queue<Node *> listDelete; //! danh sách các khu cấn xóa
        for (int i = 0; areaTable.size() && i < number; i++)
        {
            //* lấy ra phần tử đầu tiên trong heap
            Node *nodeDelete = areaTable[0];
            swap(areaTable[0], areaTable[areaTable.size() - 1]);
            areaTable.pop_back();
            this->ReHeap_down(0);

            //* đưa vào danh sách cần xóa
            listDelete.push(nodeDelete);
        }

        //* trả lại heap
        areaTable = areaTableNew;

        //* đuổi num khách hàng tại num khu vực
        while (listDelete.size())
        {
            //* lấy ra khu đang ở đầu đầu heap xóa number khách hàng đầu linklist
            Node *nodeDelete = listDelete.front();
            listDelete.pop();

            nodeDelete->remove(number);

            //* tìm vị trí của nó trong heap
            int index = 0;
            while (areaTable[index] != nodeDelete)
                index++;

            //* trường hợp xóa hết thì xóa nó trong heap sau đó reheap down khu xuống vì đang ở đầu hàng
            if (nodeDelete->size() == 0)
            {
                swap(areaTable[index], areaTable[areaTable.size() - 1]);
                //! xóa nó khỏi danh sách liên kết
                this->removeNode(areaTable[areaTable.size() - 1]);
                delete areaTable[areaTable.size() - 1];
                COUNTDELETE--;

                //! xóa trong heap nữa
                areaTable.pop_back();
            }
            this->ReHeap_down(index);
        }

        
    }
    //^hàm in ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    void print_pre_order(int index, int number)
    {
        if (index >= this->areaTable.size() || number <= 0)
            return;
        this->areaTable[index]->print(number);
        print_pre_order(index * 2 + 1, number);
        print_pre_order(index * 2 + 2, number);
    }
    void print_LIMITLESS(int number)
    {
        print_pre_order(0, number);
    }
    //^ ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
private:
    class Node
    {
    private:
        int ID;         //! ID của bàn đó
        list<int> head; //! lưu danh sách các result của khách hàng
        friend class RESTAURANT_Sukuna;

    public:
        Node(int ID) : ID(ID) {}
        int size() const { return head.size(); }
        //* thêm vô đầu danh sách
        void insert(int result) { head.push_front(result); }
        //* xóa ở cuối với số lượng là number cơ chế FIFO vô sớm thì cút sớm
        void remove(int number)
        {
            while (number != 0 && !head.empty())
            {
                solution << head.back() << "-" << ID << "\n";
                head.pop_back();
                number--;
            }
        }
        //* print ra number khách hàng mới đến gần nhất theo cơ chế LIFO các khách hàng gần nhất
        void print(int number)
        {
            for (list<int>::iterator it = head.begin(); number > 0 && it != head.end(); ++it, --number)
            {
                solution << ID << "-" << *it << "\n";
            }
        }
    };
};

class HuffTree_AVL
{
    class Node;

private:
    Node *root = nullptr;

public:
    ~HuffTree_AVL() { clear(root); }
    void clear(Node *node)
    {
        if (node)
        {
            clear(node->left);
            clear(node->right);
            delete node;
            COUNTDELETE--;
        }
    }
    bool found(vector<pair<char, int>> &freq_prev, char word)
    {
        for (int i = 0; i < freq_prev.size(); i++)
        {
            if (freq_prev[i].first == word)
            {
                return true;
            }
        }
        return false;
    }

    void merge(vector<pair<char, int>> &freq, int left, int middle, int right)
    {
        int leftArray = middle - left + 1;
        int rightArray = right - middle;

        vector<pair<char, int>> L, R;

        for (int i = 0; i < leftArray; i++)
        {
            L.push_back(freq[left + i]);
        }
        for (int i = 0; i < rightArray; i++)
        {
            R.push_back(freq[middle + 1 + i]);
        }

        int i = 0;
        int j = 0;
        int k = left;

        while (i < leftArray && j < rightArray)
        {
            if (L[i].second > R[j].second)
            {
                freq[k] = L[i];
                i++;
            }
            else if (L[i].second == R[j].second)
            {
                if ((L[i].first >= 'A' && L[i].first <= 'Z') && (R[j].first >= 'a' && R[j].first <= 'z'))
                {
                    freq[k] = L[i];
                    i++;
                }
                else if ((R[j].first >= 'A' && R[j].first <= 'Z') && (L[i].first >= 'a' && L[i].first <= 'z'))
                {
                    freq[k] = R[j];
                    j++;
                }
                else
                {
                    if (L[i].first > R[j].first)
                    {
                        freq[k] = L[i];
                        i++;
                    }
                    else if (L[i].first < R[j].first)
                    {
                        freq[k] = R[j];
                        j++;
                    }
                }
            }
            else
            {
                freq[k] = R[j];
                j++;
            }

            k++;
        }

        while (i < leftArray)
        {
            freq[k] = L[i];
            i++;
            k++;
        }
        while (j < rightArray)
        {
            freq[k] = R[j];
            j++;
            k++;
        }
    }
    void mergeSort(vector<pair<char, int>> &freq, int left, int right)
    {
        if (left >= right)
            return;

        int middle = left + (right - left) / 2;
        mergeSort(freq, left, middle);
        mergeSort(freq, middle + 1, right);
        merge(freq, left, middle, right);
    }
    char changeChar(pair<char, int> freq_prev){
        if (freq_prev.first >= 'A' && freq_prev.first <= 'Z')
        {
            int temp = (freq_prev.first - 'A' + freq_prev.second) % 26;
            return temp + 'A';
        }
        else if (freq_prev.first >= 'a' && freq_prev.first <= 'z')
        {
            int temp = (freq_prev.first - 'a' + freq_prev.second) % 26;
            return temp + 'a';
        }
        return 0;
    }
    char MainChangeChar(char s, pair<char,int> freq_prev){
        if (s >= 'A' && freq_prev.first <= 'Z')
        {
            int temp = (s - 'A' + freq_prev.second) % 26;
            return temp + 'A';
        }
        else if (s >= 'a' && freq_prev.first <= 'z')
        {
            int temp = (s - 'a' + freq_prev.second) % 26;
            return temp + 'a';
        }
        return 0;
    }
    vector<pair<char, int>> string_Processing(string &name)
    {
        // TODO: implement
        // TODO: implement string_Processing
        vector<pair<char, int>> freq_prev;
        for (int i = 0; i < name.length(); i++)
        {
            char word = name[i];
            if (found(freq_prev, word))
            {
                int index = 0;
                while (freq_prev[index].first != word)
                {
                    index++;
                }
                freq_prev[index].second += 1;
            }
            else
            {
                pair<char, int> myPair(name[i], 1);
                freq_prev.push_back(myPair);
            }
        }
        if (freq_prev.size() < 3)
            return {};
        string temporay = "";
        for (int i = 0; i < name.length(); i++)
        {
            int index = 0;
            if (found(freq_prev, name[i]))
            {
                while (freq_prev[index].first != name[i])
                {
                    index+=1;
                }
                temporay += MainChangeChar(name[i], freq_prev[index]);
            }
        }
        for (int i = 0; i < freq_prev.size(); i++)
        {
            freq_prev[i].first = changeChar(freq_prev[i]);
        }

        name = temporay;
        //* bước 3: công dồn freq_prev với các kí tự giống nhau sau khi mã hóa
        //^ chú ý cộng dồn lên phái đầu ví dụ dưới 'e' có 2 chỗ nên ta chọn đầu vector để giữ lại
        //! vd freq_prev = [{e,4}, {E,1}, {e,1}, {f,4}] -> kq:  freq = [{e,5}, {E,1}, {f,4}]
        // TODO
        if (freq_prev.size() < 3)
            return {};
        int index1 = 0;
        while (index1 < freq_prev.size())
        {
            int index2 = index1 + 1;
            while (index2 < freq_prev.size())
            {
                if (freq_prev[index1].first == freq_prev[index2].first)
                {
                    freq_prev[index1].second += freq_prev[index2].second;
                    freq_prev.erase(freq_prev.begin() + index2);
                    continue;
                }
                else
                {
                    index2 += 1;
                }
            }
            index1 += 1;
        }

        vector<pair<char, int>> freq;
        freq = freq_prev;
        // cout << "DEBUG" << endl;
        // cout << freq[0].first << endl;
        //* bước 4: sort chuỗi freq mới tìm được phía trên theo chiều giảm dần
        //^ chú ý nếu tuần suất hiện bằng nhau thì kí tự nào lớn hơn thì lớn hơn, kí tự hoa lớn hơn kí tự thường
        // TODO
        mergeSort(freq, 0, freq.size() - 1);

        return freq;
    }

    Node *rotateLeft(Node *root)
    {
        Node *tempPtr = root->right;
        root->right = tempPtr->left;
        tempPtr->left = root;
        return tempPtr;
    }
    Node *rotateRight(Node *root)
    {
        Node *tempPtr = root->left;
        root->left = tempPtr->right;
        tempPtr->right = root;
        return tempPtr;
    }

    int height(Node *root)
    {
        if (root == nullptr)
        {
            return 0;
        }
        return 1 + max(height(root->left), height(root->right));
    }
    Node *balanceNode(Node *node, int &count)
    {
        // TODO

        if (count >= 3)
            return node;
        // node->height = 1 + max(height(node->left), height(node->right));

        // cout << "DEBUG" << endl;

        /* cout << count << endl;
         cout << node->height << endl;
         cout << height(node->left) << endl;
         cout << height(node->right) << endl;
     */

        int valBalance = height(node->left) - height(node->right);
        if (valBalance >= -1 && valBalance <= 1)
        {
            return node;
        }
        // TH1: Left Left
        // cout << "DEBUG" << endl;
        if (valBalance > 1 && height(node->left->left) >= height(node->left->right))
        {
            count += 1;
            return rotateRight(node);
        }

        // TH2: Left Right
        if (valBalance > 1 && height(node->left->left) < height(node->left->right))
        {
            node->left = rotateLeft(node->left);
            count += 1;

            return rotateRight(node);
        }

        // TH3: Right Right
        if (valBalance < -1 && height(node->right->right) >= height(node->right->left))
        {
            count += 1;
            return rotateLeft(node);
        }

        // TH4: Right Left
        if (valBalance < -1 && height(node->right->right) < height(node->right->left))
        {
            node->right = rotateRight(node->right);
            count+=1;

            return rotateLeft(node);
        }
        return node;
    }

    //* tiến hành đệ quy theo preOrder -> nếu count >= 3 thì dừng lại không cân bằng nữa
    Node *balanceTree(Node *node, int count = 0)
    {
        if (node == nullptr || count == 1)
            return node;
        node = balanceNode(node, count);
        node->left = balanceTree(node->left, count);
        node->right = balanceTree(node->right, count);
        return node;
    }

    Node *buildHuff(vector<pair<char, int>> freq)
    {
        // TODO: implement

        // TODO: implement
        if (freq.empty())
            return nullptr;
        //* bước 1 : chuyển freq thành build theo thứ tự 0 -> n
        // TODO: này không làm được đăng kí môn đi nha
        vector<Node *> build;
        for (int i = 0; i < freq.size(); i++)
        {
            build.push_back(new Node(freq[i].second, freq[i].first, nullptr, nullptr));
            COUNTDELETE++;
        }
        // cout << "DEBUG" << endl;

        /*for (int i = 0; i < build.size(); i++){
            cout << build[i]->c << " ";
        }
        */

        while (build.size() > 1)
        {
            // TODO: lấy ra node nhỏ nhất thứ nhất và nhỏ nhất thứ 2 (phần tử cuối vector)
            Node *smallest = build.back();
            build.pop_back();
            Node *secondSmallest = build.back();
            build.pop_back();
            // TODO: tạo ra node nới có con bên trái là node nhỏ nhất và bên phải là node nhỏ nhất thứ 2 -> cập nhật weight, height của node mới
            //^ chú ý : cập nhật height, weight
            int count = 0;
            Node *newNode = new Node(smallest->weight + secondSmallest->weight, '\0', smallest, secondSmallest);
            COUNTDELETE++;
            // newNode->height = max(smallest->height, secondSmallest->height) + 1;
            // cout << "DEBUG" << endl;
            /*for (int i = 0; i < build.size(); i++)
            {
                cout << newNode->left->c << " ";
                cout << newNode->right->c << " ";
                cout << newNode->height << " ";
                cout << newNode->weight << " ";
            }*/
            newNode = balanceTree(newNode, count);
            newNode = balanceTree(newNode, count);
            newNode = balanceTree(newNode, count);
            // cout << "DEBUG" << endl;

            // TODO: đưa node mới vào trong vector -> đảm bảo vector luôn giảm dần như ban đầu
            if (build.empty())
            {
                build.push_back(newNode);
            }
            else if (newNode->weight < build.back()->weight)
                build.push_back(newNode);
            else
            {
                int i = build.size() - 1;
                bool add = false;
                for (; i >= 0; i--)
                {
                    if (build[i]->weight > newNode->weight)
                    {
                        build.insert(build.begin() + i + 1, newNode);
                        add = true;
                        // DEBUG
                        /*cout << build.size() << endl;
                        for (int j = 0; j < build.size(); j++){
                            cout << build[j]->weight << " ";
                        }
                        cout << endl;
                        */
                        break;
                    }
                }

                if (i == -1 && add == false)
                {

                    build.insert(build.begin(), newNode);
                    add = true;
                    /* cout << "DEBUG" << endl;
                     cout << build.size() << endl;
                     for (int j = 0; j < build.size(); j++)
                     {
                         cout << build[j]->weight << " ";
                     }
                     cout << endl;
                     */
                }
            }

            //^ chú ý nếu bằng nhau thì xem như node mới luôn lớn hơn các node bằng giá trị weight -> ý là xếp nó gần head hơn
        }
        return build[0];
    }

    //* TIẾN HÀNH đệ quy để lấy ra ra kết quả encoding
    //^ chú ý: cứ node bên trái thì mã hóa là '0', node bên phải mã hóa là '1'.
    void encodingHuffman_rec(vector<string> &encoding, Node *node, string s = "")
    {
        // TODO: implement encoding
        // TODO
        if (node == nullptr)
            return;
        if (node->c != '\0')
        {
            encoding[node->c] = s;
            return;
        }
        if (node != nullptr && node->c == '\0')
        {
            encodingHuffman_rec(encoding, node->left, s + '0');
            encodingHuffman_rec(encoding, node->right, s + '1');
        }
    }
    //* đầu vào là 1 cây và name đã được mã hóa Caesar -> đầu ra là result kết quả cần tìm.
    int powerof2(int power)
    {
        int result = 1;
        if (power == 0)
            return 1;
        for (int i = 0; i < power; i++)
        {
            result *= 2;
        }
        return result;
    }
    int stringToint(string temp)
    {
        int result = 0;
        int power = temp.length() - 1;
        for (int i = 0; i < temp.length(); i++)
        {
            if (temp[i] == '0')
            {
                power -= 1;
            }
            else if (temp[i] == '1')
            {
                result += powerof2(power);
                power -= 1;
            }
        }
        return result;
    }
    int encodingHuffman(Node *root, string nameCaesar)
    {
        // TODO: implement encoding
        if (root->left == nullptr && root->right == nullptr)
            return 0;
        //* bước 1: lấy chuỗi kết quả của các kí tự đã mã hóa
        //* ví dụ cây 2('a', 'b') ta lưu encoding['a'] = '0' và encoding['b'] = '1'
        vector<string> encoding(256, "");
        encodingHuffman_rec(encoding, root);

        //* bước 2 lấy ra 10 kí tự nhị phân cuối sau khi mã hóa nameCaesar thành mã nhị phân lấy từ phải đên trái
        //! VD : 00000000000000000001 -> kq: 10000000000
        //^ chú ý: đừng có mà giải mã hết nameCaesar -> giải mã khi nào đủ 10 kí tự nhị phân là dừng
        // TODO
        /*cout <<"nameCaesar"<<nameCaesar << endl;
        cout << "**********\n"
             << encoding['a'] << endl
             << encoding['d'] << endl
             << "**********\n"
             << endl;
             */
        string binaryCode = "";
        int length = nameCaesar.length();
        for (int i = length - 1; i >= 0; i--)
        {
            if (binaryCode.length() >= 10)
                break;
            binaryCode.insert(0, encoding[nameCaesar[i]]);
        }
        // cout << binaryCode << endl;
        string temp = "";
        if (binaryCode.length() <= 10)
        {
            reverse(binaryCode.begin(), binaryCode.end());
            temp = binaryCode;
        }
        else
        {
            int index = binaryCode.length() - 1;
            for (int i = 0; i < 10; i++)
            {
                temp += binaryCode[index];
                index -= 1;
            }
        }
        // cout << temp << endl;
        //* bước 3 mã hóa binary sang thập phân -> này ez rồi
        int result = 0;
        // TODO
        // cout << temp << endl;
        result = stringToint(temp);
        // cout << "DEBUG" << endl;

        //* kiểm tra test thôi nếu bạn thầy mình bị sai
        // cout << "nameCaesar = " << nameCaesar << endl;
        // cout << "encoding : ";
        // for(int i = 0; i < encoding.size(); i++)
        // {
        //     if(encoding[i] != "") cout << char(i) << "=" << encoding[i] << " - ";
        // }
        // cout << "\nbinary = " << binary << endl;
        // cout << "result = " << result << endl;
        //********************

        return result;
    }

    int encode(string name)
    {

        //* bước 1 xử lí chuỗi thu được list để tới phần sau
        vector<pair<char, int>> freq = this->string_Processing(name);
        if (freq.size() == 0)
            return -1;

        
        this->clear(root);
        root = this->buildHuff(freq);
        if (root->left == nullptr && root->right == nullptr)
            return 0;

        int result = this->encodingHuffman(root, name);
        //! BỎ hết khối luôn

        return result;
    }

   

    void print_recursive(Node *node)
    {
        if (node == nullptr)
            return;
        print_recursive(node->left);
        if (node->c == '\0')
            solution << node->weight << "\n";
        else
            solution << node->c << "\n";
        print_recursive(node->right);
    }
    void print_HAND() { print_recursive(root); }

private:
    class Node
    {
    public:
        int weight;
        int height;
        char c;
        Node *left;
        Node *right;
        friend class HuffTree_AVL;

    public:
        Node(int weight, char c = '\0', Node *left = nullptr, Node *right = nullptr) : height(1), weight(weight), c(c), left(left), right(right) {}
    };
};

class JJK_RESTAURANT_OPERATIONS
{
private:
    HuffTree_AVL New_customers_arrive;
    RESTAURANT_Gojo hash;
    RESTAURANT_Sukuna heap;

public:
    void LAPSE(string name)
    {
        //* mã hóa HuffTree_AVL kết quả là 10 kí tự nhị phân cuối chuyển sang thập phân
        if (name[0] >= '0' && name[0] <= '9') //! BỎ lúc nộp
        {
            int result = stoi(name);
            if (result % 2 == 1)
                hash.insertAreaTable(result);
            else
                heap.insertAreaTable(result);
            return;
        }

        int result = New_customers_arrive.encode(name);
        if (result == -1)
            return;

        if (result % 2 == 1)
            hash.insertAreaTable(result);
        else
            heap.insertAreaTable(result);
    }

    //* xử lí nhà hàng gojo
    void KOKUSEN() { hash.remove_KOKUSEN(); }
    void LIMITLESS(int num) { hash.print_LIMITLESS(num); }

    //* xử lí nhà hàng Sukuna
    void KEITEIKEN(int num) { heap.remove_KEITEIKEN(num); }
    void CLEAVE(int num) { heap.print_LIMITLESS(num); }

    //* xử lý HuffTree_AVL
    void HAND() { New_customers_arrive.print_HAND(); }
};



void simulate(string filename)
{

    ifstream ss(filename);
    string str, name;
    int num;

    ss >> str;
    ss >> MAXSIZE; //* nhập maxsize đầu tiên

    JJK_RESTAURANT_OPERATIONS *NOT_LIKE_CODE = new JJK_RESTAURANT_OPERATIONS();
    COUNTDELETE++;
    // //* xử lí file
    while (ss >> str)
    {
        if (str == "LAPSE") // LAPSE <NAME>
        {
            ss >> name;
            NOT_LIKE_CODE->LAPSE(name);
        }
        else if (str == "KOKUSEN") // KOKUSEN
        {
            NOT_LIKE_CODE->KOKUSEN();
        }
        else if (str == "KEITEIKEN") // KEITEIKEN <NUM>
        {
            ss >> num;
            NOT_LIKE_CODE->KEITEIKEN(num);
        }
        else if (str == "HAND") // HAND
        {
            NOT_LIKE_CODE->HAND();
        }
        else if (str == "LIMITLESS") // LIMITLESS <NUM>
        {
            ss >> num;
            NOT_LIKE_CODE->LIMITLESS(num);
        }
        else if (str == "CLEAVE") // CLEAVE <NUM>
        {
            ss >> num;
            NOT_LIKE_CODE->CLEAVE(num);
        }
    }
    delete NOT_LIKE_CODE;
    COUNTDELETE--;
}
