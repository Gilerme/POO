#include "farmacia/dermocosmetico.hpp"

#include <sstream>
#include <utility>

int Dermocosmetico::vivos_ = 0;
int Dermocosmetico::criados_ = 0;

Dermocosmetico::Dermocosmetico(std::string codigo,
                               std::string nome,
                               std::string fabricante,
                               double precoBase,
                               std::string indicacaoPele,
                               int fatorProtecao)
    : ItemFarmacia(std::move(codigo),
                   std::move(nome),
                   std::move(fabricante),
                   precoBase),
      indicacaoPele_(std::move(indicacaoPele)),
      fatorProtecao_(fatorProtecao) {
    ++vivos_;
    ++criados_;
}

Dermocosmetico::~Dermocosmetico() {
    --vivos_;
}

int Dermocosmetico::vivos() noexcept {
    return vivos_;
}

int Dermocosmetico::criados() noexcept {
    return criados_;
}

const std::string& Dermocosmetico::indicacaoPele() const noexcept {
    return indicacaoPele_;
}

int Dermocosmetico::fatorProtecao() const noexcept {
    return fatorProtecao_;
}

double Dermocosmetico::calcularPrecoFinal() const {
    return precoBase();
}

std::string Dermocosmetico::detalhesDispensacao() const {
    std::ostringstream oss;
    oss << "Dermocosmetico | Indicacao: " << indicacaoPele_;
    if (fatorProtecao_ > 0) {
        oss << " | FPS " << fatorProtecao_;
    }
    return oss.str();
}