/*
        TUẦN SAU SẼ HỎI LẠI NHỮNG GÌ CÓ TRONG FILE NÀY
*/

#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// ------------------- Vehicle -------------------
class Vehicle {  // mục đích viết tách biệt để dễ quản lý và tái sử dụng code một cách hiệu quả
    protected:  /* mục đích để lớp con sau kế thừa có thể truy cập => hàm display() của car dòng thứ 91 => thử test đổi << protected >> thử đi
                                                                                                        => sử dụng ID, name, weight */
        int ID;
        string name;
        double weight;

    public:
        Vehicle(int id = 0, string n = "", double w = 0) { // hàm dựng(constructor): mục đích khởi tạo giá trị ban đầu mà đề bài yêu cầu
            // kiểm tra các ràng buộc của đề bài => nếu << vi phạm >> thì << ném lỗi >> nhưng << không dừng chương trình >>
            if (id < 0) throw invalid_argument("ID cannot be negative"); 
            if (w < 0) throw invalid_argument("Weight cannot be negative");
            if (n.empty()) throw invalid_argument("Name cannot be empty");
            // khởi tao giá trị khi không vi phạm ràng buộc
            ID = id;
            name = n;
            weight = w;
        }

        /* Accessors và Mutators => đảm bảo tính đóng gói (bao đóng của dữ liệu) */

        // Accessors (để lấy giá trị)
        int getID() const { return ID; }
        string getName() const { return name; }
        double getWeight() const { return weight; }

        // Mutators (để gán giá trị)
        void setID(int id) {
            if (id < 0) throw invalid_argument("ID cannot be negative");
            ID = id;
        }
        void setName(const string& n) {
            if (n.empty()) throw invalid_argument("Name cannot be empty");
            name = n;
        }
        void setWeight(double w) {
            if (w < 0) throw invalid_argument("Weight cannot be negative");
            weight = w;
        }

        // Operator == (so sánh theo weight)
        bool operator==(const Vehicle& other) const { // từ khóa phía << sau cùng >> đảm bảo không thay đổi giá trị của đối tượng hiện tại
            /* mục đích là để tránh tạo một vùng nhớ để lưu đối tượng truyền vào một cách tạm thời (dùng toán tử tham chiếu: << & >>) => dùng chính đối tượng truyền vào
                                và cũng không muốn thay đổi giá trị của đối tượng hiện tại (dùng toán tử tham chiếu trước kiểu dữ liệu: << const Vehicle >> ) */

            return this->weight == other.weight; 
            /* so sánh theo weight => tường minh sẽ là:
                if (this->weight == other.weight)
                    return true;
                else 
                    return false;
            */
        }

        friend istream &operator>>(istream &is,Vehicle &v) { // Bỏ const
            is >> v.ID >> v.name >> v.weight;
            if (v.ID < 0) throw invalid_argument("ID cannot be negative");
            if (v.weight < 0) throw invalid_argument("Weight cannot be negative");
            return is; // Thêm return
        }

        virtual void display() const { // dùng virtual để có thể ghi đè (override) hàm này trong lớp con
            cout << "Vehicle[ID=" << ID << ", Name=" << name 
                << ", Weight=" << weight << "]" << endl;
        }

        virtual ~Vehicle() {}
};

// ------------------- Car -------------------
class Car : public Vehicle { // kế thừa từ Vehicle => Car là một loại Vehicle
    private:
        int nbSeats; // Thêm biến thành viên số chỗ ngồi

    public:
        Car(int id = 0, string n = "", double w = 0, int seats = 0)
            : Vehicle(id, n, w) 
        {
            if (seats < 0) throw invalid_argument("Seats cannot be negative");
            nbSeats = seats;
        }

        int getSeats() const { return nbSeats; }
        void setSeats(int s) {
            if (s < 0) throw invalid_argument("Seats cannot be negative");
            nbSeats = s;
        }

        void display() const override { // override => áp dụng vtable trong c++ để gọi đúng hàm display() của lớp con
            cout<< "Car[ID=" << ID << ", Name=" << name 
                << ", Weight=" << weight 
                << ", Seats=" << nbSeats << "]" << endl;
        }
};

// ------------------- Linked List -------------------
class Node {
    public:
        Vehicle* data; /* đây là một con trỏ => lưu địa chỉ của một đối tượng cụ thể
                             mục đích để lưu trữ con trỏ đến Vehicle hoặc Car (tận dụng tính đa hình trong OOP) */

                    /////////// Tìm hiểu về UPCASTING trong C++ giúp mình => QUANG TRỌNG LẮM ĐẤY ///////////

        Node* next; // đây là con trỏ đến Node tiếp theo trong danh sách liên kết

        Node(Vehicle* v) : data(v), next(nullptr) {} /* hàm khởi tạo, kiểu dữ liệu là 1 con trỏ đến Vehicle 
                                                        => dùng con trỏ để trùng kiểu dữ liệu với data 
                                                        => quay lên đọc để hiểu vì sao cần dùng con trỏ cho dữ liệu truyền vào */
};

class VehicleList { /* Đây là danh sách liên kết đơn mà ta sẽ thao tác 
                        => Các thao tác chính được thực hiện trên LIST. Gồm: add, delete, display */
    private:
        Node* head;

    public:
        VehicleList() : head(nullptr) {}

        void add(Vehicle* v) { // áp dụng cho cả vùng nhớ Vehicle và Car vì Car có kế thừa từ Vehicle
            Node* newNode = new Node(v);
            if (!head) { // if(head == null) 
                head = newNode;
            } else {
                Node* temp = head;
                while (temp->next) temp = temp->next;
                temp->next = newNode;
            }
        }

        void display() const { // áp dụng cho cả vùng nhớ Vehicle và Car vì Car có kế thừa từ Vehicle
            Node* temp = head; // khởi tạo một con trỏ temp copy địa chỉ của head => chỉ copy chứ không thao tác thay đổi được head !!!!
            while (temp) { // while(temp != null) => << dừng khi temp == null >> => đến null thì đã hiển thị hết danh sách rồi
                temp->data->display(); // con trỏ temp trỏ đ
                temp = temp->next;
            }
        }

        ~VehicleList() {
            Node* temp;
            while (head) { // while(head != null) => <<  dừng khi head == null  >> => đến null thì đã xóa hết danh sách rồi
                temp = head;
                head = head->next;
                delete temp->data;  // Giải phóng data của Vehicle
                delete temp;        // giải phóng Node
        }
    }
};

// ------------------- Main -------------------
int main() {
    try {
        VehicleList list; // Khởi tạo list ban đầu

        // Vehicle
        list.add(new Vehicle(1, "Bike", 100));
        /* viết tường mình:
            Vehicle* v1 = new Vehicle(1, "Bike", 100);  một đối tượng của Vehicle được tạo trên vùng nhớ << Heap >> => vùng nhớ Heap là vùng nhớ động => có được khi ta cấp phát động
            list.add(v1);        
        */
        list.add(new Vehicle(2, "Truck", 5000));


        // Car   
        list.add(new Car(3, "Sedan", 1500, 4));
        /* Viết tường minh:
            Vehicle* c1 = new Car(3, "Sedan", 1500, 4);  quá trình upcasting được thực hiện ở đây => quá trình upcasting là quá trình chuyển đổi từ lớp con sang lớp cha
            list.add(c1);            
        */

        list.add(new Car(4, "SUV", 2000, 7));
        list.add(new Car(5, "Coupe", 1400, 2));
        list.add(new Car(6, "Van", 2500, 8));
        list.add(new Car(7, "Pickup", 2200, 5));
        list.add(new Car(8, "Bus", 8000, 40));
        list.add(new Car(9, "MiniBus", 3000, 15));
        list.add(new Car(10, "Cabriolet", 1600, 2));

        cout << "=== Vehicle List ===" << endl;
        list.display();

        // Test operator==
        Vehicle v1(11, "Test1", 500);
        Vehicle v2(12, "Test2", 500);
        cout << "v1 == v2 is " << (v1 == v2 ? "True" : "False") << endl;

    } catch (const exception& e) {
        cerr << "Exception: " << e.what() << endl;
    }

    // cout<< "Enter Vehicle details (ID Name Weight): ";
    // Vehicle *V = new Vehicle();  // chỉnh cái hàm tạo Vehicle(xóa mấy cái throws trong hàm dựng) lại mới có thể nhập được dữ liệu vào !!!!
    // còn nếu không thì tạo một hàm mới dùng để nhập cho từng thằng rồi truyền vào lúc khởi tạo đối tượng Vehicle, Car
    // cin >> *V;  

    return 0;
}

// Note:
/* Mục đích học cấu trúc dữ liệu và giải thuật để, nêu ra được ưu nhược điểm của từng cấu trúc dữ liệu, 
                từ đó lựa chọn cấu trúc dữ liệu phù hợp với bài toán đang giải quyết */

// phân biệt     -> và .        trong C++:
/*      -> : dùng cho con trỏ (pointer) để truy cập thành viên của đối tượng mà con trỏ trỏ tới
        .  : dùng cho đối tượng (object) để truy cập thành viên của chính đối tượng đó
*/ 

// mục đích của việc sử dụng linkedlist là khi ta không muốn giới hạn số lượng phần tử chỉ có n phần tử khi sử dụng array
// Nhược điểm của Linked List => truy cập phần tử chậm hơn array, tốn bộ nhớ hơn array (vì phải lưu thêm con trỏ next)