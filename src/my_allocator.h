#include <iostream>
#include <new>
// MaxElements кол во выделяемых за раз эоементов
template <typename T, std::size_t MaxElements>
class MyAllocator
{
private:
    T *pool_ = nullptr;    // адрес начала коробки с памятью из которой поочереди выдаются элементы
    std::size_t used_ = 0; // Сколько элементов уже выдано из пула
public:
    using value_type = T;    // псевдоним типа
    MyAllocator() = default; // пока оставила по умолчанию

    // конструктор копирования
    template <typename U, size_t MaxElements1>
    MyAllocator(const MyAllocator<U, MaxElements> &) {};
    template <typename U>
    struct rebind
    {
        using other = MyAllocator<U, MaxElements>;
    };
    // выдклкние памяти под n элементов
    T *allocate(std::size_t n)
    {
        // при первом общаращении сращу а=памями на максимуи
        if (pool_ == nullptr)
        {
            pool_ = static_cast<T *>(::operator new(MaxElements * sizeof(T)));
        }
        // если просят больше чкм осталось ошибка
        if (used_ + n > MaxElements)
            throw std::bad_alloc{};
        T *rez = pool_ + used_;
        used_ = used_ + n;
        return rez;
    };
    void deallocate(T *p, std::size_t n) {
    };
    ~MyAllocator()
    {
        if (pool_ != nullptr)
            ::operator delete(pool_);
    }
};

template <typename T, std::size_t N1, typename U, std::size_t N2>
bool operator==(const MyAllocator<T, N1> &a, const MyAllocator<U, N2> &b)
{
    return false;
}
template <typename T, std::size_t N1, typename U, std::size_t N2>
bool operator!=(const MyAllocator<T, N1> &a, const MyAllocator<U, N2> &b)
{
    return false;
}
