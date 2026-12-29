#include "Preview.h"

#include <QLabel>
#include <QVBoxLayout>

Preview::Preview() {
    auto layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("hi"));
    layout->addWidget(new QLabel("bye"));
}
