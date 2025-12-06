#include <QApplication>
#include <QPushButton>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // 버튼 생성
    QPushButton button("Click here");
    button.resize(200, 60);

    // 클릭 이벤트 연결
    QObject::connect(&button, &QPushButton::clicked, []() {
        QMessageBox::information(nullptr, "Qt", "Hello Qt");
    });

    button.show();

    return app.exec();
}

