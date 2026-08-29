#include <iostream>
#include <string>
#include <type_traits>

template <typename U>
struct is_string_type : std::disjunction<
    std::is_same<std::decay_t<U>, std::string>,
    std::is_same<std::decay_t<U>, const char*>,
    std::is_same<std::decay_t<U>, char*>
> {};

using namespace std;

template<class T>
class ArrayList{
    private:
        unsigned int size = 0;
        T* arr;

        void swap(T& arg1, T& arg2){
            T tmp = arg1;
            arg1 = arg2;
            arg2 = tmp;
        }

        void s_append(const T arg){
            T* tmp = new T[size + 1];
            for(int i = 0; i < size; i++) tmp[i] = arr[i];
            tmp[size] = arg;
            size++;
            delete[] arr;
            arr = tmp; 
        }

        void s_pop(const T arg){
            int target = -1;
            for(int i = 0; i < size; i++){
                if(arr[i] == arg){
                    target = i;
                    break;
                }
            }

            if(target == -1) return;

            T* tmp = new T[size - 1];
            unsigned int tmpIndex = 0;
            for(int i = 0; i < size; i++){
                if(i != target){
                    tmp[tmpIndex++] = arr[i];
                }
            }
            size--;
            delete[] arr;
            arr = tmp;
        }

    public:
        ArrayList() : size(0), arr(nullptr){}

        template <typename... Args>
        ArrayList(const Args... args){
            constexpr bool condition = (
                ([]() {
                    if constexpr (std::is_same_v<T, std::string>) {
                        return is_string_type<Args>::value;
                    } else {
                        return std::is_same_v<T, std::decay_t<Args>>;
                    }
                }()) && ...
            );
            static_assert(condition, 
            "Raise Error due to incorrect type of input!"
            );

            size = sizeof...(args);
            arr = new T[size];
            int i = 0;
            ((arr[i++] = args), ...);
        }

        ArrayList(const ArrayList& other) {
            size = other.size;
            if (other.arr) {
                arr = new T[size];
                for (int i = 0; i < size; i++) arr[i] = other.arr[i];
            } else {
                arr = nullptr;
            }
        }

        ~ArrayList(){
            delete[] arr;
        }

        const int getSize(){
            return size;
        }

        const T* getArray() {
            return arr;
        }

        //contain function return the amount of specific existed instances
        //@param arg is a required parameter to search
        unsigned int contain(const T arg){
            unsigned int count = 0;
            for(int i = 0; i < size; i++){
                if(arr[i] == arg) count++;
            }
            return count;
        }

        //indexOf function returns the index where the code first encounters its parameter
        //@param arg is a required parameter to search.
        //@note If argument isn't existed in array, function will return -1.
        int indexOf(const T arg){
            for(int i = 0; i < size; i++){
                if(arr[i] == arg) return i;
            }
            return -1;
        }

        // replace function is to overwrite first occurrence of specific instance.
        // @param arg1 is required parameter to replace
        // @param arg2 is required parameter being replaced
        void replace(const T arg1, const T arg2){
            int index = indexOf(arg2);
            if(index == -1) return;
            arr[index] = arg1; 
        }

        // Simple append function add more elements
        // @param args are instances inserted after existed elements within array
        template <typename... Args>
        void append(const Args... args){
            constexpr bool condition = (
                ([]() {
                    if constexpr (std::is_same_v<T, std::string>) {
                        return is_string_type<Args>::value;
                    } else {
                        return std::is_same_v<T, std::decay_t<Args>>;
                    }
                }()) && ...
            );
            static_assert(condition,"\nRaise Error due to incorrect type of input!");
            (s_append(args), ...);
        }

        // Simple pop function removes the existed elements within array.
        // @param args are to search any existed elements as targets to remove from array.
        // @note Element is removed one from specific existed elements within array by passing argument.
        // It means that if there are two elements same things, can only remove once a time, unless insert another exact same thing.
        // It only removes element where the code first encounters.
        template <typename... Args>
        void pop(const Args... args){
            constexpr bool condition = (
                ([]() {
                    if constexpr (std::is_same_v<T, std::string>) {
                        return is_string_type<Args>::value;
                    } else {
                        return std::is_same_v<T, std::decay_t<Args>>;
                    }
                }()) && ...
            );
            static_assert(condition, "\nRaise Error due to incorrect type of input!");
            if(size == 0) return;
            (s_pop(args), ...);
        }

        //omitByIndex function is to remove element by given index
        void omitByIndex(const unsigned int index){
            if(index >= size) return;
            T* tmp = new T[size - 1];
            int tmp_index = 0;
            for(int i = 0; i < size; i++){
                if(i != tmp_index) tmp[tmp_index++] = arr[i];
            }
            size--;
            delete[] arr;
            arr = tmp;
        }

        /*
        *! \brief Sorting Items through array.
        *
        * @param ascending boolean argument is assigned to true, result returns from the lowest to the highest. Or if false, returns from the highest to the lowest.
        * @param maniputation integer argument is assigned to this given integer, result as follows:
        ** 0 : Sorted array by numbers, chars or bools
        ** 1 : Sorted array by first character inside string
        ** 2 : Sorted array by length of string
        * @note No arguments to this type of function, the function will use the default arguments.
        * @warning Define its arguments correctly to its type!
        */
        void sort(const bool ascending = true, 
            const int manipulation = 0){

            if constexpr (std::is_class_v<T> && !is_same_v<T, string>) {
                //this one needs to be implemented by lambda function.
                cout << "Can't perform sorting class/struct type." << endl;
                return;
            };

            for(int i = 0; i < size - 1; i++){
                for(int j = 0; j < size - i - 1; j++){
                    
                    bool shouldSwap = false;
                    
                    if(ascending){
                        // 1. General Sort for everything (Numbers, chars, bools, and alphabetical strings)
                        if(manipulation == 0) {
                            if (arr[j] > arr[j + 1]) shouldSwap = true;
                        }
                        // 2. String-specific manipulations guarded by C++17 compile-time checks
                        if constexpr (is_same_v<T, string>) {
                            if(manipulation == 1) { // Sort by first character ASCII value
                                if(int(arr[j][0]) > int(arr[j + 1][0])) shouldSwap = true;
                            }
                            if(manipulation == 2) { // Sort by length of string
                                if(arr[j].length() > arr[j + 1].length()) shouldSwap = true;
                            }
                        }
                    }
                    else { // Descending sort
                        if(manipulation == 0) {
                            if(arr[j] < arr[j + 1]) shouldSwap = true;
                        }
                        if constexpr (std::is_same_v<T, std::string>) {
                            if(manipulation == 1) {
                                if(int(arr[j][0]) < int(arr[j + 1][0])) shouldSwap = true;
                            }
                            if(manipulation == 2) {
                                if(arr[j].length() < arr[j + 1].length()) shouldSwap = true;
                            }
                        }
                    }

                    if(shouldSwap) {
                        swap(arr[j], arr[j + 1]);
                    }
                }
            }
        }

        ArrayList& operator=(const ArrayList& other) {
            if (this != &other) {
                delete[] arr;
                size = other.size;
                if (other.arr) {
                    arr = new T[size];
                    for (int i = 0; i < size; i++) arr[i] = other.arr[i];
                } 
                else 
                {
                    arr = nullptr;
                }
            }
            return *this;
        }

        template <typename C>
        friend ostream& operator<<(ostream& output, const ArrayList<C>& arr);
};

template <typename C>
ostream& operator<<(ostream& output, const ArrayList<C>& arr){
    output << ((arr.size != 0) ? "[ " : "[");
    for(unsigned int i = 0; i < arr.size; i++){
        cout << arr.arr[i] << ((i != arr.size - 1) ? ", " : "");
    }
    output << ((arr.size != 0) ? " ]" : "]");
    return output;
};

int main(){
    //assign and output
    // ArrayList<int> a(78, 90, 34);
    // cout << "output a :";
    // cout << a << endl;

    // ArrayList<bool> b(true, false, true, false);
    // cout << "output b :";
    // cout << b << endl;

    // ArrayList<string> c("MengYing", "MengHong", "MengLy");
    // cout << "output c :";
    // cout << c << endl;

    // ArrayList<int> a1(a);
    // cout << "output a1 : " << a1 << endl;
    // cout << "output a : " << a << endl;
    // ArrayList<int> a2; a2 = a1;
    // cout << "output a2 : " << a2 << endl;

    // //append
    // ArrayList<int> d;
    // cout << "previous : " << d << endl;
    // d.append(45, 67, 90);
    // cout << "After : " << d << endl;

    // ArrayList<string> e;
    // cout << "previous : " << e << endl;
    // e.append("Hello", "Good");
    // cout << "After : " << e << endl;

    // //pop
    // ArrayList<int> f(56, 90, 23, 45);
    // cout << "previous : " << f << endl;
    // f.pop(56, 23);
    // cout << "After : " << f << endl;

    // ArrayList<string> g("Wow", "Said", "Bulleyes");
    // cout << "previous : " << g << endl;
    // g.pop("Wow", "Said");
    // cout << "After : " << g << endl;

    // //indexOf
    // ArrayList<string> h("Wow", "Said", "Bulleyes");
    // cout << h << endl;
    // cout << "index : " << h.indexOf("Wow") << endl;

    // ArrayList<int> j(90, 34, 45);
    // cout << "previous : " << j << endl;
    // cout << "index : " << j.indexOf(34) << endl;

    // //omitByIndex
    // ArrayList<int> k(90, 34, 45);
    // cout << "previous : " << k << endl;
    // k.omitByIndex(1);
    // cout << "After : " << k << endl;

    // ArrayList<string> l("Wow", "Said", "Bulleyes");
    // cout << "previous : " << l << endl;
    // l.omitByIndex(2);
    // cout << "After : " << l << endl;

    // //sort
    // ArrayList<int> m(90, 34, 45);
    // cout << "previous : " << m << endl;
    // m.sort();
    // cout << "After : " << m << endl;

    ArrayList<string> n("Wow", "Said", "Bulleyes");
    cout << "previous : " << n << endl;
    n.sort(true, 1);
    cout << "After : " << n << endl;

    cout << "previous : " << n << endl;
    n.sort(false, 2);
    cout << "After : " << n << endl;

    return 0;
}
