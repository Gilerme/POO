#ifndef FARMACIA_MEDICAMENTO_COMUM_HPP
#define FARMACIA_MEDICAMENTO_COMUM_HPP

#include "farmacia/item_farmacia.hpp"

class MedicamentoComum final : public ItemFarmacia {
private:
    std::string posologia_;
    double descontoConvenio_;

    static int vivos_;
    static int criados_;

public:
    MedicamentoComum(std::string codigo,
                     std::string nome,
                     std::string fabricante,
                     double precoBase,
                     std::string posologia,
                     double descontoConvenio);

    ~MedicamentoComum() override;

    static int vivos() noexcept;
    static int criados() noexcept;

    const std::string& posologia() const noexcept;
    double descontoConvenio() const noexcept;

    double calcularPrecoFinal() const override;
    std::string detalhesDispensacao() const override;
};

#endif