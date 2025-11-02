#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPalette>

QT_BEGIN_NAMESPACE
class QLineEdit;
class QPushButton;

namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    struct ButtonAndEdit{
        QPushButton*        btn;
        QLineEdit*          edit;
        QPalette::ColorRole role;
    };
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void applyButtonSlot();
    void elementButtonClickedSlot(QObject*obj);
    void lcdButtonClickedSlot();
    void setDarkPaletteSlot();
    void setDarkBluePaletteSlot();
    void setStandardPalettSlot();
private:
    Ui::Widget *ui;

    void    setupDefault();
    QString firstToUpper(QString str);
    void updateColorValues();

    QList<ButtonAndEdit> list;
    QPalette defaultPalette;

};
#endif // WIDGET_H
