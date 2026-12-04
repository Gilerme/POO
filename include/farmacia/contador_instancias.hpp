#ifndef FARMACIA_CONTADOR_INSTANCIAS_HPP
#define FARMACIA_CONTADOR_INSTANCIAS_HPP

template <typename T>
class ContadorInstancias {
public:
    inline static int vivos = 0;
    inline static int criados = 0;

protected:
    ContadorInstancias() noexcept {
        ++vivos;
        ++criados;
    }

    ContadorInstancias(const ContadorInstancias&) noexcept {
        ++vivos;
        ++criados;
    }

    ContadorInstancias& operator=(const ContadorInstancias&) noexcept = default;

    ~ContadorInstancias() noexcept {
        --vivos;
    }
};

#endif