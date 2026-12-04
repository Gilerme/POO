#ifndef FARMACIA_ITEM_FARMACIA_HPP
#define FARMACIA_ITEM_FARMACIA_HPP

#include <ostream>
#include <string>

class ItemFarmacia {
private:
    std::string codigo_;
    std::string nome_;
    std::string fabricante_;
    double precoBase_;

protected:
    std::string formatarMoeda(double valor) const;

public:
    ItemFarmacia(std::string codigo,
                 std::string nome,
                 std::string fabricante,
                 double precoBase);

    virtual ~ItemFarmacia() = default;

    ItemFarmacia(const ItemFarmacia&) = delete;
    ItemFarmacia& operator=(const ItemFarmacia&) = delete;

    const std::string& codigo() const noexcept;
    const std::string& nome() const noexcept;
    const std::string& fabricante() const noexcept;
    double precoBase() const noexcept;

    std::string formatarEtiqueta() const;

    virtual bool requerReceitaControlada() const noexcept;
    virtual double calcularPrecoFinal() const = 0;
    virtual std::string detalhesDispensacao() const = 0;
};

std::ostream& operator<<(std::ostream& os, const ItemFarmacia& item);

#endif