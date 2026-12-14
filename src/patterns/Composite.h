#pragma once

#include <string>
#include <vector>
using namespace std;

#include "patterns/Strategy.h"
#include "util/Format.h"

// =============================================================================================
// COMPOSITE PATTERN  (not in the labs: written in the same style)
//
// "Pay 100 from my wallet and the rest in cash" is one payment made of smaller payments.
//
//   Component  PaymentStrategy                       (Strategy.h)
//   Leaves     CashPayment, CardPayment, WalletPayment
//   Composite  SplitPayment   IS-A PaymentStrategy and HAS-A list of PaymentStrategy
//
// Because SplitPayment is a PaymentStrategy, Checkout uses it exactly like cash or card and did
// not change at all. If one part fails, the parts already paid are refunded.
// =============================================================================================

class SplitPayment : public PaymentStrategy {
private:
    vector<PaymentStrategy*> parts;    // children that pay a fixed amount (e.g. the wallet)
    vector<double> amounts;            // how much each child pays
    PaymentStrategy* rest = nullptr;   // the child that pays whatever is left (e.g. cash)

    vector<PaymentStrategy*> paidParts;   // what pay() really charged, to refund if needed
    vector<double> paidAmounts;

public:
    void addPart(PaymentStrategy* part, double amount) {
        parts.push_back(part);
        amounts.push_back(roundToCents(amount));
    }

    void setRest(PaymentStrategy* part) { rest = part; }

    bool pay(double total) override {
        paidParts.clear();
        paidAmounts.clear();

        // 1) Who pays how much: the fixed parts, then the rest.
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

        // 2) Each child pays its own share (delegation, like the decorator calling the item inside).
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

    // Gives money back, starting with the part that was charged last.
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

    // "Wallet + Cash": the names of the children that really paid.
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

    // The split payment owns its children.
    ~SplitPayment() override {
        for (PaymentStrategy* p : parts) delete p;
        delete rest;
    }
};
