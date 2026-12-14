#include <QApplication>

#include "janela_farmacia.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    JanelaFarmacia janela;
    janela.show();

    return app.exec();
}