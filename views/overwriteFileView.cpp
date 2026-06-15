#include "overwriteFileView.h"

OverwriteFileView::OverwriteFileView(QString* _name, QString* _message,
                                     QString* _launcherAction):View(_name,_message,_launcherAction)
{
    createGridGroupBox();
    createAcceptCancelButtonBox();
    configure();
}
OverwriteFileView::~OverwriteFileView(){}

void OverwriteFileView::setViewController(QDialog *_vc)
{
    viewController = _vc;
    linkSignalsToViewController();
}

void OverwriteFileView::linkSignalsToViewController()
{
    connect(buttonBox,  SIGNAL(accepted())  , viewController, SLOT(confirmOverwrite()));
    connect(buttonBox,  SIGNAL(rejected())  , viewController, SLOT(cancelOverwrite()));
}

void OverwriteFileView::createAcceptCancelButtonBox()
{
    buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
}

void OverwriteFileView::createGridGroupBox()
{
    gridGroupBox = new QGroupBox(tr(""));
    gridLayout = new QGridLayout;

    overwriteConfirmatio_label = new QLabel(tr("A file with this name already exists. Do you want to overwrite it?"));
    gridLayout->addWidget(overwriteConfirmatio_label, 0, 0);

    gridLayout->setColumnStretch(1, 10);
    gridLayout->setColumnStretch(2, 20);
    gridLayout->setHorizontalSpacing(10);
    gridLayout->setVerticalSpacing(20);
    gridGroupBox->setLayout(gridLayout);
}

void OverwriteFileView::configure()
{
    mainLayout = new QVBoxLayout;
    mainLayout->addWidget(gridGroupBox);
    mainLayout->addWidget(buttonBox);
    setLayout(mainLayout);

    setWindowTitle(tr("Overwrite File View"));
}
