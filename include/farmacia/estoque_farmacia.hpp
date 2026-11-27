#ifndef FARMACIA_ESTOQUE_FARMACIA_HPP
#define FARMACIA_ESTOQUE_FARMACIA_HPP

#include <memory>
#include <vector>
#include "farmacia/item_farmacia.hpp"

class EstoqueFarmacia : private std::vector<std::unique_ptr<ItemFarmacia>> {
private:
    using Base = std::vector<std::unique_ptr<ItemFarmacia>>;

public:
    EstoqueFarmacia() = default;

    using Base::begin;
    using Base::cbegin;
    using Base::cend;
    using Base::empty;
    using Base::end;
    using Base::size;

    // R12: operador membro que insere item no estoque e devolve *this
    EstoqueFarmacia& operator+=(std::unique_ptr<ItemFarmacia> item);

    void adicionar(std::unique_ptr<ItemFarmacia> item);
    double calcularValorTotal() const;
};

#endif