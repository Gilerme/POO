#ifndef FARMACIA_DERMOCOSMETICO_HPP
#define FARMACIA_DERMOCOSMETICO_HPP

#include "farmacia/item_farmacia.hpp"

class Dermocosmetico final : public ItemFarmacia {
private:
    std::string indicacaoPele_;
    int fatorProtecao_;

    static int vivos_;
    static int criados_;

public:
    Dermocosmetico(std::string codigo,
                   std::string nome,
                   std::string fabricante,
                   double precoBase,
                   std::string indicacaoPele,
                   int fatorProtecao);

    ~Dermocosmetico() override;

    static int vivos() noexcept;
    static int criados() noexcept;

    const std::string& indicacaoPele() const noexcept;
    int fatorProtecao() const noexcept;

    double calcularPrecoFinal() const override;
    std::string detalhesDispensacao() const override;
};

#endif