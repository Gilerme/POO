#include "farmacia/item_farmacia.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

ItemFarmacia::ItemFarmacia(std::string codigo,
                           std::string nome,
                           std::string fabricante,
                           double precoBase)
    : codigo_(std::move(codigo)),
      nome_(std::move(nome)),
      fabricante_(std::move(fabricante)),
      precoBase_(precoBase) {}

std::string ItemFarmacia::formatarMoeda(double valor) const {
    std::ostringstream oss;
    oss << "R$ " << std::fixed << std::setprecision(2) << valor;
    return oss.str();
}

const std::string& ItemFarmacia::codigo() const noexcept {
    return codigo_;
}

const std::string& ItemFarmacia::nome() const noexcept {
    return nome_;
}

const std::string& ItemFarmacia::fabricante() const noexcept {
    return fabricante_;
}

double ItemFarmacia::precoBase() const noexcept {
    return precoBase_;
}