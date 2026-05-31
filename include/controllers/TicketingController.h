#pragma once

#include "entities/Ticket.h"
#include "entities/Passenger.h"
#include "entities/Trip.h"
#include "entities/IFareCalculator.h"
#include "datastructs/LinkedList.h"
#include "utilities/CustomString.h"

class TicketingController {
private:
    LinkedList<Ticket*> m_tickets;
    LinkedList<IFareCalculator*> m_fareStrategies;

public:
    TicketingController();
    ~TicketingController();

    // Ticket operations
    Ticket* issueTicket(Passenger* p, Trip* t, IFareCalculator* calculator, bool isPeakHour);
    bool validateTicket(int ticketId);
    bool refundTicket(int ticketId);

    Ticket* findTicketById(int ticketId) const;

    void addFareStrategy(IFareCalculator* strategy);

    int getTotalTickets() const;
};