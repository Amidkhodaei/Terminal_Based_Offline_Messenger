#include "Conversations.h"

int Conversations::counter = 1;

Conversations::Conversations() {
    this->ID = counter;
    counter++;
}
