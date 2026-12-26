---
title: Everyone gets the same ticket
kind: fix
hint: The tests call price() through a pointer to Ticket. What has to be true for the real object to decide?
hint: In Ticket: virtual int price() const and virtual ~Ticket() = default;. Then add override in both derived classes. The compiler will show you which one has a different signature.
---
A child pays half, and a group pays for each person. But every ticket costs 12, and the program also deletes the tickets in a way C++ does not allow. Fix the classes. There are three problems.
