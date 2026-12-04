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

bool ItemFarmacia::requerReceitaControlada() const noexcept {
    return false;
}

std::string ItemFarmacia::formatarEtiqueta() const {
    std::ostringstream oss;
    oss << "[" << codigo_ << "] " << nome_ << " (" << fabricante_ << ")\n"
        << "  Preco base: " << formatarMoeda(precoBase_)
        << " | Preco final: " << formatarMoeda(calcularPrecoFinal()) << "\n"
        << "  Dispensacao: " << detalhesDispensacao();
    return oss.str();
}

std::ostream& operator<<(std::ostream& os, const ItemFarmacia& item) {
    return os << item.formatarEtiqueta();
}