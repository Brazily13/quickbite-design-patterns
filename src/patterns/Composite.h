#pragma once

#include <string>
#include <vector>
using namespace std;

#include "patterns/Strategy.h"
#include "util/Format.h"

// =============================================================================================
// COMPOSITE PATTERN
// Component: PaymentStrategy (Strategy.h). Leaves: CashPayment, CardPayment, WalletPayment.
// Composite: SplitPayment, a payment made of smaller payments.
// Use: "pay 100 from my wallet and the rest in cash". Checkout treats it like any other payment.
// =============================================================================================

// One payment split across several payment methods.
class SplitPayment : public PaymentStrategy {
private:
    vector<PaymentStrategy*> parts;    // methods that pay a fixed amount
    vector<double> amounts;            // the fixed amount for each part
    PaymentStrategy* rest = nullptr;   // method that pays what is left

    vector<PaymentStrategy*> paidParts;   // parts that were charged, for refunds
    vector<double> paidAmounts;           // how much each of those was charged

public:
    // Adds a method that pays a fixed amount.
    void addPart(PaymentStrategy* part, double amount) {
        parts.push_back(part);
        amounts.push_back(roundToCents(amount));
    }

    void setRest(PaymentStrategy* part) { rest = part; }   // sets who pays the rest

    // Charges each part. If one fails, refunds the ones already charged and returns false.
    bool pay(double total) override {
        paidParts.clear();
        paidAmounts.clear();

        // 1) Plan who pays how much: fixed parts first, then the rest.
        vector<PaymentStrategy*> plan = parts;
        vector<double> planAmounts = amounts;
        double fixedTotal = 0;
        for (double a : amounts) fixedTotal += a;
        if (fixedTotal > total + 0.005) {
            message = "the parts add up to " + fixed2(fixedTotal) + ", more than the total " + fixed2(total) + ".";
            return false;
        }
        double left = roundToCents(total - fixedTotal);
        if (left > 0) {
            if (rest == nullptr) {
                message = "nothing was chosen to pay the remaining " + fixed2(left) + ".";
                return false;
            }
            plan.push_back(rest);
            planAmounts.push_back(left);
        }

        // 2) Each part pays its share.
        message = "";
        for (int i = 0; i < (int)plan.size(); i++) {
            if (planAmounts[i] <= 0) continue;
            if (!plan[i]->pay(planAmounts[i])) {
                string failure = plan[i]->getMessage();
                double alreadyPaid = 0;
                for (double a : paidAmounts) alreadyPaid += a;
                message = failure;
                if (alreadyPaid > 0) {
                    refund(alreadyPaid);   // undo the parts that were already charged
                    message = failure + " " + message;
                }
                return false;
            }
            paidParts.push_back(plan[i]);
            paidAmounts.push_back(planAmounts[i]);
            message += (message.empty() ? "" : " ") + plan[i]->getMessage();
        }
        return true;
    }

    // Gives money back, newest part first.
    void refund(double amount) override {
        message = "";
        double left = roundToCents(amount);
        while (left > 0 && !paidParts.empty()) {
            double part = min(left, paidAmounts.back());
            paidParts.back()->refund(part);
            message += (message.empty() ? "" : " ") + paidParts.back()->getMessage();
            left = roundToCents(left - part);
            paidAmounts.back() = roundToCents(paidAmounts.back() - part);
            if (paidAmounts.back() <= 0) {
                paidParts.pop_back();
                paidAmounts.pop_back();
            }
        }
    }

    // Names of the parts joined, e.g. "Wallet + Cash".
    string getName() const override {
        vector<PaymentStrategy*> used = paidParts;
        if (used.empty()) {
            used = parts;
            if (rest != nullptr) used.push_back(rest);
        }
        string name;
        for (PaymentStrategy* p : used) {
            name += (name.empty() ? "" : " + ") + p->getName();
        }
        return name.empty() ? "Split" : name;
    }

    // Deletes the parts it owns.
    ~SplitPayment() override {
        for (PaymentStrategy* p : parts) delete p;
        delete rest;
    }
};
