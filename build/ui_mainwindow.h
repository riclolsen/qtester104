/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.12.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QPushButton *pbSendCommandsButton;
    QLabel *label_5;
    QLabel *lbStatus;
    QLineEdit *leCmdValue;
    QLineEdit *leMasterAddress;
    QLabel *label_4;
    QLineEdit *leIPRemoto;
    QPushButton *pbGI;
    QLabel *label;
    QComboBox *cbCmdAsdu;
    QPushButton *pbConnect;
    QLabel *label_8;
    QLabel *label_3;
    QLineEdit *leLinkAddress;
    QLabel *label_7;
    QSplitter *splitter;
    QPlainTextEdit *lwLog;
    QTableWidget *twPontos;
    QCheckBox *cbSBO;
    QCheckBox *cbPointMap;
    QPushButton *pbCopyVals;
    QLabel *lbCopyright;
    QHBoxLayout *horizontalLayoutCmdAddress;
    QLineEdit *leCmdAddressLow;
    QLineEdit *leCmdAddressMid;
    QLineEdit *leCmdAddressHigh;
    QLineEdit *leCmdAddress;
    QLabel *label_2;
    QLabel *label_6;
    QLabel *lbMode;
    QLineEdit *lePort;
    QLabel *label_9;
    QComboBox *cbCmdDuration;
    QLineEdit *leASDUAddr;
    QPushButton *pbCopyClipb;
    QCheckBox *cb888Mode;
    QCheckBox *cbAutoScroll;
    QCheckBox *cbLog;
    QComboBox *cbTheme;
    QCheckBox *cbEnableTls;
    QMenuBar *menuBar;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1488, 465);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName("centralWidget");
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName("gridLayout");
        gridLayout->setContentsMargins(-1, -1, -1, 0);
        pbSendCommandsButton = new QPushButton(centralWidget);
        pbSendCommandsButton->setObjectName("pbSendCommandsButton");

        gridLayout->addWidget(pbSendCommandsButton, 3, 0, 1, 1);

        label_5 = new QLabel(centralWidget);
        label_5->setObjectName("label_5");

        gridLayout->addWidget(label_5, 2, 1, 1, 1);

        lbStatus = new QLabel(centralWidget);
        lbStatus->setObjectName("lbStatus");

        gridLayout->addWidget(lbStatus, 1, 6, 1, 1);

        leCmdValue = new QLineEdit(centralWidget);
        leCmdValue->setObjectName("leCmdValue");

        gridLayout->addWidget(leCmdValue, 3, 2, 1, 1);

        leMasterAddress = new QLineEdit(centralWidget);
        leMasterAddress->setObjectName("leMasterAddress");

        gridLayout->addWidget(leMasterAddress, 1, 5, 1, 1);

        label_4 = new QLabel(centralWidget);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 0, 5, 1, 1);

        leIPRemoto = new QLineEdit(centralWidget);
        leIPRemoto->setObjectName("leIPRemoto");

        gridLayout->addWidget(leIPRemoto, 1, 2, 1, 1);

        pbGI = new QPushButton(centralWidget);
        pbGI->setObjectName("pbGI");

        gridLayout->addWidget(pbGI, 1, 1, 1, 1);

        label = new QLabel(centralWidget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 2, 3, 1, 1);

        cbCmdAsdu = new QComboBox(centralWidget);
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->addItem(QString());
        cbCmdAsdu->setObjectName("cbCmdAsdu");

        gridLayout->addWidget(cbCmdAsdu, 3, 4, 1, 1);

        pbConnect = new QPushButton(centralWidget);
        pbConnect->setObjectName("pbConnect");

        gridLayout->addWidget(pbConnect, 1, 0, 1, 1);

        label_8 = new QLabel(centralWidget);
        label_8->setObjectName("label_8");

        gridLayout->addWidget(label_8, 2, 5, 1, 1);

        label_3 = new QLabel(centralWidget);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 0, 4, 1, 1);

        leLinkAddress = new QLineEdit(centralWidget);
        leLinkAddress->setObjectName("leLinkAddress");

        gridLayout->addWidget(leLinkAddress, 1, 4, 1, 1);

        label_7 = new QLabel(centralWidget);
        label_7->setObjectName("label_7");

        gridLayout->addWidget(label_7, 2, 4, 1, 1);

        splitter = new QSplitter(centralWidget);
        splitter->setObjectName("splitter");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(splitter->sizePolicy().hasHeightForWidth());
        splitter->setSizePolicy(sizePolicy);
        splitter->setMaximumSize(QSize(16777215, 16777215));
        splitter->setOrientation(Qt::Orientation::Horizontal);
        lwLog = new QPlainTextEdit(splitter);
        lwLog->setObjectName("lwLog");
        sizePolicy.setHeightForWidth(lwLog->sizePolicy().hasHeightForWidth());
        lwLog->setSizePolicy(sizePolicy);
        QFont font;
        font.setFamilies({QString::fromUtf8("Courier New")});
        font.setPointSize(9);
        lwLog->setFont(font);
        lwLog->setVerticalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOn);
        lwLog->setHorizontalScrollBarPolicy(Qt::ScrollBarPolicy::ScrollBarAlwaysOn);
        lwLog->setUndoRedoEnabled(false);
        lwLog->setLineWrapMode(QPlainTextEdit::LineWrapMode::NoWrap);
        lwLog->setReadOnly(true);
        lwLog->setMaximumBlockCount(20000);
        splitter->addWidget(lwLog);
        twPontos = new QTableWidget(splitter);
        twPontos->setObjectName("twPontos");
        sizePolicy.setHeightForWidth(twPontos->sizePolicy().hasHeightForWidth());
        twPontos->setSizePolicy(sizePolicy);
        twPontos->setAlternatingRowColors(true);
        splitter->addWidget(twPontos);

        gridLayout->addWidget(splitter, 6, 0, 1, 7);

        cbSBO = new QCheckBox(centralWidget);
        cbSBO->setObjectName("cbSBO");

        gridLayout->addWidget(cbSBO, 3, 6, 1, 1);

        cbPointMap = new QCheckBox(centralWidget);
        cbPointMap->setObjectName("cbPointMap");
        cbPointMap->setChecked(true);

        gridLayout->addWidget(cbPointMap, 5, 6, 1, 1);

        pbCopyVals = new QPushButton(centralWidget);
        pbCopyVals->setObjectName("pbCopyVals");

        gridLayout->addWidget(pbCopyVals, 5, 5, 1, 1);

        lbCopyright = new QLabel(centralWidget);
        lbCopyright->setObjectName("lbCopyright");
        QFont font1;
        font1.setItalic(true);
        lbCopyright->setFont(font1);

        gridLayout->addWidget(lbCopyright, 0, 0, 1, 2);

        horizontalLayoutCmdAddress = new QHBoxLayout();
        horizontalLayoutCmdAddress->setSpacing(6);
        horizontalLayoutCmdAddress->setObjectName("horizontalLayoutCmdAddress");
        leCmdAddressLow = new QLineEdit(centralWidget);
        leCmdAddressLow->setObjectName("leCmdAddressLow");

        horizontalLayoutCmdAddress->addWidget(leCmdAddressLow);

        leCmdAddressMid = new QLineEdit(centralWidget);
        leCmdAddressMid->setObjectName("leCmdAddressMid");

        horizontalLayoutCmdAddress->addWidget(leCmdAddressMid);

        leCmdAddressHigh = new QLineEdit(centralWidget);
        leCmdAddressHigh->setObjectName("leCmdAddressHigh");

        horizontalLayoutCmdAddress->addWidget(leCmdAddressHigh);

        leCmdAddress = new QLineEdit(centralWidget);
        leCmdAddress->setObjectName("leCmdAddress");

        horizontalLayoutCmdAddress->addWidget(leCmdAddress);


        gridLayout->addLayout(horizontalLayoutCmdAddress, 3, 1, 1, 1);

        label_2 = new QLabel(centralWidget);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 0, 2, 1, 1);

        label_6 = new QLabel(centralWidget);
        label_6->setObjectName("label_6");

        gridLayout->addWidget(label_6, 2, 2, 1, 1);

        lbMode = new QLabel(centralWidget);
        lbMode->setObjectName("lbMode");

        gridLayout->addWidget(lbMode, 0, 6, 1, 1);

        lePort = new QLineEdit(centralWidget);
        lePort->setObjectName("lePort");

        gridLayout->addWidget(lePort, 1, 3, 1, 1);

        label_9 = new QLabel(centralWidget);
        label_9->setObjectName("label_9");

        gridLayout->addWidget(label_9, 0, 3, 1, 1);

        cbCmdDuration = new QComboBox(centralWidget);
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->addItem(QString());
        cbCmdDuration->setObjectName("cbCmdDuration");

        gridLayout->addWidget(cbCmdDuration, 3, 5, 1, 1);

        leASDUAddr = new QLineEdit(centralWidget);
        leASDUAddr->setObjectName("leASDUAddr");

        gridLayout->addWidget(leASDUAddr, 3, 3, 1, 1);

        pbCopyClipb = new QPushButton(centralWidget);
        pbCopyClipb->setObjectName("pbCopyClipb");

        gridLayout->addWidget(pbCopyClipb, 5, 3, 1, 1);

        cb888Mode = new QCheckBox(centralWidget);
        cb888Mode->setObjectName("cb888Mode");
        cb888Mode->setChecked(false);

        gridLayout->addWidget(cb888Mode, 5, 4, 1, 1);

        cbAutoScroll = new QCheckBox(centralWidget);
        cbAutoScroll->setObjectName("cbAutoScroll");
        cbAutoScroll->setChecked(true);

        gridLayout->addWidget(cbAutoScroll, 5, 2, 1, 1);

        cbLog = new QCheckBox(centralWidget);
        cbLog->setObjectName("cbLog");
        cbLog->setChecked(true);

        gridLayout->addWidget(cbLog, 5, 1, 1, 1);

        cbTheme = new QComboBox(centralWidget);
        cbTheme->addItem(QString());
        cbTheme->addItem(QString());
        cbTheme->setObjectName("cbTheme");

        gridLayout->addWidget(cbTheme, 5, 0, 1, 1);

        cbEnableTls = new QCheckBox(centralWidget);
        cbEnableTls->setObjectName("cbEnableTls");

        gridLayout->addWidget(cbEnableTls, 2, 0, 1, 1);

        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 1488, 26));
        MainWindow->setMenuBar(menuBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName("statusBar");
        MainWindow->setStatusBar(statusBar);
        QWidget::setTabOrder(pbConnect, pbGI);
        QWidget::setTabOrder(pbGI, leIPRemoto);
        QWidget::setTabOrder(leIPRemoto, lePort);
        QWidget::setTabOrder(lePort, leLinkAddress);
        QWidget::setTabOrder(leLinkAddress, leMasterAddress);
        QWidget::setTabOrder(leMasterAddress, pbSendCommandsButton);
        QWidget::setTabOrder(pbSendCommandsButton, leCmdAddressLow);
        QWidget::setTabOrder(leCmdAddressLow, leCmdAddressMid);
        QWidget::setTabOrder(leCmdAddressMid, leCmdAddressHigh);
        QWidget::setTabOrder(leCmdAddressHigh, leCmdAddress);
        QWidget::setTabOrder(leCmdAddress, leCmdValue);
        QWidget::setTabOrder(leCmdValue, leASDUAddr);
        QWidget::setTabOrder(leASDUAddr, cbCmdAsdu);
        QWidget::setTabOrder(cbCmdAsdu, cbCmdDuration);
        QWidget::setTabOrder(cbCmdDuration, cbSBO);
        QWidget::setTabOrder(cbSBO, pbCopyVals);
        QWidget::setTabOrder(pbCopyVals, cb888Mode);
        QWidget::setTabOrder(cb888Mode, cbPointMap);
        QWidget::setTabOrder(cbPointMap, lwLog);
        QWidget::setTabOrder(lwLog, twPontos);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        pbSendCommandsButton->setText(QCoreApplication::translate("MainWindow", "Send Command", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "Command Address", nullptr));
        lbStatus->setText(QCoreApplication::translate("MainWindow", "Connection State", nullptr));
#if QT_CONFIG(tooltip)
        leCmdValue->setToolTip(QCoreApplication::translate("MainWindow", "Enter value for command\n"
"Use 0 or 1 for digital single\n"
"Use 1 or 2 for digital double", nullptr));
#endif // QT_CONFIG(tooltip)
        label_4->setText(QCoreApplication::translate("MainWindow", "Local Link Address (OA)", nullptr));
        pbGI->setText(QCoreApplication::translate("MainWindow", "GI", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "ASDU Addr.", nullptr));
        cbCmdAsdu->setItemText(0, QCoreApplication::translate("MainWindow", "45: Single - C_SC_NA_1", nullptr));
        cbCmdAsdu->setItemText(1, QCoreApplication::translate("MainWindow", "46: Double - C_DC_NA_1", nullptr));
        cbCmdAsdu->setItemText(2, QCoreApplication::translate("MainWindow", "47: Reg. Step - C_RC_NA_1", nullptr));
        cbCmdAsdu->setItemText(3, QCoreApplication::translate("MainWindow", "58: Single with time tag - C_SC_TA_1", nullptr));
        cbCmdAsdu->setItemText(4, QCoreApplication::translate("MainWindow", "59: Double with time tag - C_DC_TA_1", nullptr));
        cbCmdAsdu->setItemText(5, QCoreApplication::translate("MainWindow", "60: Reg. Step with time tag - C_RC_TA_1", nullptr));
        cbCmdAsdu->setItemText(6, QCoreApplication::translate("MainWindow", "48: Set-point normalised value - C_SE_NA_1", nullptr));
        cbCmdAsdu->setItemText(7, QCoreApplication::translate("MainWindow", "49: Set-point scaled value - C_SE_NB_1", nullptr));
        cbCmdAsdu->setItemText(8, QCoreApplication::translate("MainWindow", "50: Set-point short floating point value - C_SE_NC_1", nullptr));
        cbCmdAsdu->setItemText(9, QCoreApplication::translate("MainWindow", "61: Set-point normalised value with time tag - C_SE_TA_1", nullptr));
        cbCmdAsdu->setItemText(10, QCoreApplication::translate("MainWindow", "62: Set-point scaled value with time tag - C_SE_TB_1", nullptr));
        cbCmdAsdu->setItemText(11, QCoreApplication::translate("MainWindow", "63: Set-point short floating point value with time tag - C_SE_TC_1", nullptr));
        cbCmdAsdu->setItemText(12, QCoreApplication::translate("MainWindow", "51: Bitstring of 32 bits - C_BO_NA_1", nullptr));
        cbCmdAsdu->setItemText(13, QCoreApplication::translate("MainWindow", "64: Bitstring of 32 bits with time tag - C_BO_TA_1", nullptr));
        cbCmdAsdu->setItemText(14, QCoreApplication::translate("MainWindow", "101: Counter Interrogation Command - C_CI_NA_1", nullptr));
        cbCmdAsdu->setItemText(15, QCoreApplication::translate("MainWindow", "102: Read Command - C_RD_NA_1", nullptr));
        cbCmdAsdu->setItemText(16, QCoreApplication::translate("MainWindow", "103: Clock Syncronization - C_CS_NA_1", nullptr));
        cbCmdAsdu->setItemText(17, QCoreApplication::translate("MainWindow", "104: Test Command, IEC-101 only - C_TS_NA_1", nullptr));
        cbCmdAsdu->setItemText(18, QCoreApplication::translate("MainWindow", "105: Reset Process Command - C_RP_NA_1", nullptr));
        cbCmdAsdu->setItemText(19, QCoreApplication::translate("MainWindow", "106: Delay Acquisition Command, IEC-101 only - C_CD_NA_1", nullptr));
        cbCmdAsdu->setItemText(20, QCoreApplication::translate("MainWindow", "107: Test Command with time tag - C_TS_TA_1", nullptr));
        cbCmdAsdu->setItemText(21, QCoreApplication::translate("MainWindow", "110: Parameter of measured normalized value - P_ME_NA_1", nullptr));
        cbCmdAsdu->setItemText(22, QCoreApplication::translate("MainWindow", "111: Parameter of measured scaled value - P_ME_NB_1", nullptr));
        cbCmdAsdu->setItemText(23, QCoreApplication::translate("MainWindow", "112: Parameter of measured short floating point value - P_ME_NC_1", nullptr));
        cbCmdAsdu->setItemText(24, QCoreApplication::translate("MainWindow", "113: Parameter activation - P_AC_NA_1", nullptr));

        pbConnect->setText(QCoreApplication::translate("MainWindow", "Connect", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "Command Duration / KPA", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Remote Link Address (CA)", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Command Type", nullptr));
        cbSBO->setText(QCoreApplication::translate("MainWindow", "SBO", nullptr));
        cbPointMap->setText(QCoreApplication::translate("MainWindow", "Point Mapping", nullptr));
        pbCopyVals->setText(QCoreApplication::translate("MainWindow", "Copy Map", nullptr));
        lbCopyright->setText(QCoreApplication::translate("MainWindow", "copyright message", nullptr));
#if QT_CONFIG(tooltip)
        leCmdAddressLow->setToolTip(QCoreApplication::translate("MainWindow", "Low Octet", nullptr));
#endif // QT_CONFIG(tooltip)
        leCmdAddressLow->setPlaceholderText(QCoreApplication::translate("MainWindow", "Low", nullptr));
#if QT_CONFIG(tooltip)
        leCmdAddressMid->setToolTip(QCoreApplication::translate("MainWindow", "Mid Octet", nullptr));
#endif // QT_CONFIG(tooltip)
        leCmdAddressMid->setPlaceholderText(QCoreApplication::translate("MainWindow", "Mid", nullptr));
#if QT_CONFIG(tooltip)
        leCmdAddressHigh->setToolTip(QCoreApplication::translate("MainWindow", "High Octet", nullptr));
#endif // QT_CONFIG(tooltip)
        leCmdAddressHigh->setPlaceholderText(QCoreApplication::translate("MainWindow", "High", nullptr));
#if QT_CONFIG(tooltip)
        leCmdAddress->setToolTip(QCoreApplication::translate("MainWindow", "Enter the command object address (24-bit Decimal)", nullptr));
#endif // QT_CONFIG(tooltip)
        label_2->setText(QCoreApplication::translate("MainWindow", "Remote IP Address", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Command Value", nullptr));
        lbMode->setText(QCoreApplication::translate("MainWindow", "Mode", nullptr));
        label_9->setText(QCoreApplication::translate("MainWindow", "Port", nullptr));
        cbCmdDuration->setItemText(0, QCoreApplication::translate("MainWindow", "0 = QU:no additional definition", nullptr));
        cbCmdDuration->setItemText(1, QCoreApplication::translate("MainWindow", "1 = QU:short pulse", nullptr));
        cbCmdDuration->setItemText(2, QCoreApplication::translate("MainWindow", "2 = QU:long pulse", nullptr));
        cbCmdDuration->setItemText(3, QCoreApplication::translate("MainWindow", "3 = QU:persistent output", nullptr));
        cbCmdDuration->setItemText(4, QCoreApplication::translate("MainWindow", "0 = KPA:unused", nullptr));
        cbCmdDuration->setItemText(5, QCoreApplication::translate("MainWindow", "1 = KPA:threshold", nullptr));
        cbCmdDuration->setItemText(6, QCoreApplication::translate("MainWindow", "2 = KPA:filter", nullptr));
        cbCmdDuration->setItemText(7, QCoreApplication::translate("MainWindow", "3 = KPA:lolimit", nullptr));
        cbCmdDuration->setItemText(8, QCoreApplication::translate("MainWindow", "4 = KPA:hilimit", nullptr));

#if QT_CONFIG(tooltip)
        leASDUAddr->setToolTip(QCoreApplication::translate("MainWindow", "Put here the ASDU address for commands.\n"
"If empty will use remote link address.", nullptr));
#endif // QT_CONFIG(tooltip)
        pbCopyClipb->setText(QCoreApplication::translate("MainWindow", "Copy Log", nullptr));
        cb888Mode->setText(QCoreApplication::translate("MainWindow", "8-8-8 IOA Format", nullptr));
        cbAutoScroll->setText(QCoreApplication::translate("MainWindow", "AutoScroll", nullptr));
        cbLog->setText(QCoreApplication::translate("MainWindow", "Log Messages", nullptr));
        cbTheme->setItemText(0, QCoreApplication::translate("MainWindow", "Light", nullptr));
        cbTheme->setItemText(1, QCoreApplication::translate("MainWindow", "Dark", nullptr));

#if QT_CONFIG(tooltip)
        cbTheme->setToolTip(QCoreApplication::translate("MainWindow", "Change application theme", nullptr));
#endif // QT_CONFIG(tooltip)
        cbEnableTls->setText(QCoreApplication::translate("MainWindow", "TLS", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
