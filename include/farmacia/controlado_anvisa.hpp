#ifndef FARMACIA_CONTROLADO_ANVISA_HPP
#define FARMACIA_CONTROLADO_ANVISA_HPP

#include <string>

class ControladoAnvisa {
public:
    virtual ~ControladoAnvisa() = default;

    virtual bool exigeRetencaoReceita() const = 0;
    virtual std::string tipoReceituario() const = 0;
};

#endif