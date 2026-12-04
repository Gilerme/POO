#ifndef FARMACIA_DERMOCOSMETICO_HPP
#define FARMACIA_DERMOCOSMETICO_HPP

#include "farmacia/contador_instancias.hpp"
#include "farmacia/item_farmacia.hpp"

class Dermocosmetico final : public ItemFarmacia,
                             public ContadorInstancias<Dermocosmetico> {
private:
    std::string indicacaoPele_;
    int fatorProtecao_;

public:
    Dermocosmetico(std::string codigo,
                   std::string nome,
                   std::string fabricante,
                   double precoBase,
                   std::string indicacaoPele,
                   int fatorProtecao);

    ~Dermocosmetico() override = default;

    const std::string& indicacaoPele() const noexcept;
    int fatorProtecao() const noexcept;

    double calcularPrecoFinal() const override;
    std::string detalhesDispensacao() const override;
};

#endif