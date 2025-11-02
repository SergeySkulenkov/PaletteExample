#include "widget.h"
#include "ui_widget.h"
#include <QStyleFactory>
#include <QColorDialog>
#include <QSignalMapper>
#include <QList>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    ui->disableEdit->setDisabled(true);
    ui->disableButton->setDisabled(true);


    QList <ButtonAndEdit> tList {
        {ui->activWindowBtn,          ui->activWindowEdit,          QPalette::Window},
        {ui->activWindowTextBtn,      ui->activWindowTextEdit,      QPalette::WindowText},
        {ui->activBaseBtn,            ui->activBaseEdit,            QPalette::Base},
        {ui->activAlternateBaseBtn,   ui->activAlternateBaseEdit,   QPalette::AlternateBase},
        {ui->noactivToolTipBaseBtn,   ui->noactivToolTipBaseEdit,   QPalette::ToolTipBase},
        {ui->noactivToolTipTextBtn,   ui->noactivToolTipTextEdit,   QPalette::ToolTipText},
        {ui->activPlaceholderTextBtn, ui->activPlaceholderTextEdit, QPalette::PlaceholderText},
        {ui->activTextBtn,            ui->activTextEdit,            QPalette::Text},
        {ui->activButtonBtn,          ui->activButtonEdit,          QPalette::Button},
        {ui->activButtonTextBtn,      ui->activButtonTextEdit,      QPalette::ButtonText},
        {ui->activBrightTextBtn,      ui->activBrightTextEdit,      QPalette::BrightText},
        {ui->activAccentBtn,          ui->activAccentEdit,          QPalette::Accent},
        {ui->lightBtn,                ui->lightEdit,                QPalette::Light},
        {ui->midlightBtn,             ui->midlightEdit,             QPalette::Midlight},
        {ui->darkBtn,                 ui->darkEdit,                 QPalette::Dark},
        {ui->midBtn,                  ui->midEdit,                  QPalette::Mid},
        {ui->shadowBtn,               ui->shadowEdit,               QPalette::Shadow},
        {ui->highlightBtn,            ui->highlightEdit,            QPalette::Highlight},
        {ui->highlightTextBtn,        ui->highlightTextEdit,        QPalette::HighlightedText},
        {ui->linkBtn,                 ui->linkEdit,                 QPalette::Link},
        {ui->visitedLinkBtn,          ui->visitedLinkEdit,          QPalette::LinkVisited},
        {ui->disableBaseBtn,          ui->disableBaseEdit,          QPalette::Base},
        {ui->disableButtonBtn,        ui->disableButtonEdit,        QPalette::Button},

    };
    list = tList;
    setupDefault();
    QSignalMapper *mapper = new QSignalMapper(this);
    for(auto& item: list){
        connect(item.btn, &QPushButton::clicked, mapper, qOverload<>(&QSignalMapper::map));
        mapper->setMapping(item.btn, item.edit);
    }
    connect(mapper, &QSignalMapper::mappedObject,this, &Widget::elementButtonClickedSlot);

    connect(ui->applyButton, &QPushButton::clicked, this, &Widget::applyButtonSlot);
    connect(ui->lcdButton, &QPushButton::clicked, this, &Widget::lcdButtonClickedSlot);
    connect(ui->darkPaletteButton, &QPushButton::clicked, this, &Widget::setDarkPaletteSlot);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &Widget::setDarkBluePaletteSlot);
    connect(ui->standardPaletteButton, &QPushButton::clicked, this, &Widget::setStandardPalettSlot);
    connect(ui->themeComboBox, &QComboBox::currentIndexChanged, this, &Widget::applyButtonSlot);

}

Widget::~Widget()
{
    delete ui;
}

void Widget::applyButtonSlot()
{
    qApp->setStyle(QStyleFactory::create(ui->themeComboBox->currentText()));
    QPalette palette;
    for(auto& item: list){
        if(item.btn == ui->disableBaseBtn || item.btn == ui->disableButtonBtn){
            palette.setColor(QPalette::Disabled, item.role, QColor::fromString(item.edit->text()));
            continue;
        }
        palette.setColor(item.role, QColor::fromString(item.edit->text()));
    }
    qApp->setPalette(palette);


}



void Widget::elementButtonClickedSlot(QObject*obj)
{
    QLineEdit* edit = qobject_cast<QLineEdit*>(obj);
    qDebug() << edit->text();
    QColor color = QColorDialog::getColor(
        QColor(edit->text()),
        this,
        "Выбор цвета",
        QColorDialog::ShowAlphaChannel
        );
    if(!color.isValid())
        return;
    edit->setText(color.name(QColor::HexArgb));
    for(auto& item: list){
        if(edit == item.edit){
            QPalette pl;
            pl.setColor(QPalette::Button, color.name(QColor::HexArgb));
            item.btn->setPalette(pl);
            break;
        }
    }

}

void Widget::lcdButtonClickedSlot()
{
    ui->lcdNumber->setAutoFillBackground(true);
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(65,125,200));
    palette.setColor(QPalette::WindowText, QColor(70,160,230));
    palette.setColor(QPalette::Light, QColor(200,220,255));
    palette.setColor(QPalette::Dark, QColor(30,50,70));
    ui->lcdNumber->setPalette(palette);
}

void Widget::setStandardPalettSlot()
{
    qApp->setPalette(qApp->style()->standardPalette());
    updateColorValues();
}


void Widget::setDarkPaletteSlot()
{
    QPalette darkPalette;
    //Основной фон и текст окна
    darkPalette.setColor(QPalette::Window, QColor(50, 50, 50));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    //Цвет полей ввода
    darkPalette.setColor(QPalette::Base, QColor(30, 30, 30));
    //Фон и текст всплывающих подсказок
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::black);
    //Цвет текста полей ввода, таблиц и списков
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::PlaceholderText, QColor(180, 180, 180));
    //Цвет черезстрочного выделения
    darkPalette.setColor(QPalette::AlternateBase, QColor(72, 72, 72));
    //Цвет выбранных элементов
    darkPalette.setColor(QPalette::Highlight, QColor(40, 150, 235));
    darkPalette.setColor(QPalette::HighlightedText, Qt::black);
    //Цвет фона и текста кнопок
    darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    //Акцент
    darkPalette.setColor(QPalette::Accent, QColor(40, 150, 235));

    //Цвет выключенных элементов
    darkPalette.setColor(QPalette::ColorGroup::Disabled, QPalette::Button, QColor(40, 40, 40));
    darkPalette.setColor(QPalette::ColorGroup::Disabled, QPalette::ButtonText, QColor(130, 130, 130));
    darkPalette.setColor(QPalette::ColorGroup::Disabled, QPalette::Base, QColor(50, 50, 50));


    qApp->setPalette(darkPalette);
    updateColorValues();
}

void Widget::setDarkBluePaletteSlot()
{
    QPalette darkBluePalette;
    //Основной фон и текст окна
    darkBluePalette.setColor(QPalette::Window, QColor(31, 46, 70));
    darkBluePalette.setColor(QPalette::WindowText, QColor(220,234,255));
    //Цвет полей ввода
    darkBluePalette.setColor(QPalette::Base, QColor(22, 33, 50));
    //Фон и текст всплывающих подсказок
    darkBluePalette.setColor(QPalette::ToolTipBase, QColor(164,204,241));
    darkBluePalette.setColor(QPalette::ToolTipText, Qt::black);
    //Цвет текста полей ввода, таблиц и списков
    darkBluePalette.setColor(QPalette::Text, QColor(200,220,245));
    darkBluePalette.setColor(QPalette::PlaceholderText, QColor(160, 180, 200));
    //Цвет черезстрочного выделения
    darkBluePalette.setColor(QPalette::AlternateBase, QColor(43, 65, 97));
    //Цвет выбранных элементов
    darkBluePalette.setColor(QPalette::Highlight, QColor(216, 157, 63));
    darkBluePalette.setColor(QPalette::HighlightedText, Qt::black);
    //Цвет фона и текста кнопок
    darkBluePalette.setColor(QPalette::Button, QColor(36, 54,81));
    darkBluePalette.setColor(QPalette::ButtonText, Qt::white);
    darkBluePalette.setColor(QPalette::BrightText, Qt::red);
    //Цвет выключенных элементов
    darkBluePalette.setColor(QPalette::ColorGroup::Disabled, QPalette::Button, QColor(26, 44,71));
    darkBluePalette.setColor(QPalette::ColorGroup::Disabled, QPalette::ButtonText, QColor(180,200,225));
    darkBluePalette.setColor(QPalette::ColorGroup::Disabled, QPalette::Base, QColor(32, 43, 60));


    qApp->setPalette(darkBluePalette);
    updateColorValues();
}

void Widget::setupDefault()
{
    QStringList factoryList = QStyleFactory::keys();
    foreach(QString key, factoryList){
        ui->themeComboBox->addItem(firstToUpper(key));
    }
    ui->themeComboBox->setCurrentText(firstToUpper(qApp->style()->name()));
    updateColorValues();
    return;



}

QString  Widget::firstToUpper(QString str)
{
    QString firstLetter = str.left(1).toUpper();
    str.replace(0,1,firstLetter);
    return str;
}

void Widget::updateColorValues()
{
    QPalette palette;
    for(auto& item: list){
        QColor color = qApp->palette().color(item.role);
        item.edit->setText(color.name(QColor::HexArgb));
        palette.setColor(QPalette::Button, color);
        item.btn->setPalette(palette);
    }
}

