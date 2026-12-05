class NDarry:
    def __init__(self, shape, dtype=int):
        self.shape = shape
        self.ndim = len(shape)
        self.dtype = dtype
        self.offset = 0
        self.size = 1
        for i in shape:
            self.size *= i
        self.data = [dtype(0)]*self.size
        self.strides = [1]*self.ndim
        self.calculate_strides()
        

    def get(self):
        value = input("enter value :").split()
        if len(value) != self.size:
            raise ValueError("Invalid number of elements")
        self.data = list(map(self.dtype,value))
        
    def calculate_strides(self):
        for i in range(self.ndim-2,-1,-1):
            self.strides[i] = self.strides[i+1]*self.shape[i+1]


    def get_index(self, indices):
        index = self.offset
        for i in range(self.ndim):
            index += indices[i]*self.strides[i]
        return index
    def assign(self, indices,value):
        index = self.get_index(indices)
        self.data[index] = self.dtype(value)

    def read(self, indices):
        value = self.get_index(indices)
        return(self.data([value]))

def main():
    shape = tuple(map(int,input("enter shape").split()))
    a = NDarry(shape)
    a.get()
    print(a.data)
    indices = tuple(map(int, input("Enter indices: ").split()))
    print(a.read(indices))
if __name__ == "__main__":
    main()



#تابع	وظیفه
#__init__()	سازنده کلاس
#get_shape()	تشخیص ابعاد آرایه ورودی
#flatten()	تبدیل آرایه چندبعدی به یک‌بعدی
#calculate_strides()	محاسبه Strides
#get_index()	تبدیل اندیس چندبعدی به اندیس خطی
#assign()	مقداردهی عناصر
#read()	خواندن عناصر
#reshape()	تغییر شکل آرایه