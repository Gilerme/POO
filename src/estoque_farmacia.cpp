#include "farmacia/estoque_farmacia.hpp"

#include <utility>

void EstoqueFarmacia::adicionar(std::unique_ptr<ItemFarmacia> item) {
    if (item != nullptr) {
        Base::push_back(std::move(item));
    }
}

double EstoqueFarmacia::calcularValorTotal() const {
    double total = 0.0;
    for (const auto& item : *this) {
        total += item->calcularPrecoFinal();
    }
    return total;
}