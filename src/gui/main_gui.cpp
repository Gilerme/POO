#include <QApplication>
#include <QWidget>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QWidget janela;
    janela.setWindowTitle("Farmacia Viva-Bem - Balcao e Estoque");
    janela.resize(760, 520);
    janela.show();

    return app.exec();
}