#include "controllers/TicketingController.h"

// Constructor
TicketingController::TicketingController() {}

// Destructor
TicketingController::~TicketingController() {

    for (int i = 0; i < m_tickets.size(); i++) {
        delete m_tickets[i];
    }
    m_tickets.clear();

    for (int i = 0; i < m_fareStrategies.size(); i++) {
        delete m_fareStrategies[i];
    }
    m_fareStrategies.clear();
}
void TicketingController::addFareStrategy(IFareCalculator* strategy) {
    if (strategy) {
        m_fareStrategies.append(strategy);
    }
}
Ticket* TicketingController::issueTicket(
    Passenger* p,
    Trip* t,
    IFareCalculator* calculator,
    bool isPeakHour)
{
    if (!p || !t || !calculator)
        return nullptr;

    double distanceKm = 10.0; // default distance; GUI/controller may extend with RouteController distance
    int passengerCount = 1;

    double baseFare = calculator->calculateFare(distanceKm, passengerCount, isPeakHour);
    double finalFare = calculator->applyDiscount(baseFare, p->getLoyaltyPoints());

    Ticket* ticket = new Ticket();

    // FIXED: Passenger ID
    ticket->setPassengerId(p->getPassengerId());

    // FIXED: Trip ID (safe fallback style)

    ticket->setPassengerId(p->getPassengerId());
    ticket->setTripId(t->getTripId());
    ticket->setFareAmount(finalFare);
    ticket->setValidated(false);

    m_tickets.append(ticket);

    return ticket;
}
bool TicketingController::validateTicket(int ticketId) {

    Ticket* t = findTicketById(ticketId);

    if (t && !t->isValidated()) {
        t->setValidated(true);
        return true;
    }

    return false;
}
bool TicketingController::refundTicket(int ticketId) {

    for (int i = 0; i < m_tickets.size(); i++) {
        Ticket* t = m_tickets[i];

        if (t && t->getId() == ticketId) {
            delete t;
            m_tickets.remove(i);
            return true;
        }
    }

    return false;
}
Ticket* TicketingController::findTicketById(int ticketId) const {

    for (int i = 0; i < m_tickets.size(); i++) {
        Ticket* t = m_tickets[i];

        if (t && t->getId() == ticketId) {
            return t;
        }
    }

    return nullptr;
}
int TicketingController::getTotalTickets() const {
    return m_tickets.size();
}