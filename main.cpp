#include <iostream>
#include <queue>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

//structure of collect information of customer
struct Customer {
    int id;          
    int arrival;    
    int service;    
    int start;      
    int wait;       
    int depart;    
};

int main() {
    srand(time(0));
    // setter default value
 
    int N = 180;        
    int MinCus = 30;    
    int MaxCus = 100;  
    int MinServ = 2;    
    int MaxServ = 15;   
    int Cashiers = 1;  

    //input part
    cout << "Simulation minutes (default 180): ";
    cin >> N;
    cout << "Min customers: ";
    cin >> MinCus;
    cout << "Max customers: ";
    cin >> MaxCus;
    cout << "Min service time: ";
    cin >> MinServ;
    cout << "Max service time: ";
    cin >> MaxServ;
    cout << "Number of cashiers: "<<endl;
    cin >> Cashiers;
 
    //make customer (randomly)
    int totalCus = MinCus + rand() % (MaxCus - MinCus + 1);
    vector<Customer> allCustomers;

    for (int i = 0; i < totalCus; i++) {
        Customer c;
        c.id = i + 1;
        c.arrival = rand() % N; //random time when customer arrrives
        c.service = MinServ + rand() % (MaxServ - MinServ + 1);
        c.start = -1;
        c.wait = 0;
        c.depart = -1;
        allCustomers.push_back(c);
    }

    // set queue
       sort(allCustomers.begin(), allCustomers.end(),
         [](const Customer &a, const Customer &b) {
             return a.arrival < b.arrival;
         });
        

    queue<Customer> q;                 // customer queue
    vector<int> cashierBusyUntil(Cashiers, 0); // time of cashier
    vector<Customer> finished;         

    int indexNextArrival = 0;         

    for (int t = 0; t <= N; t++) {
        while (indexNextArrival < (int)allCustomers.size() &&
               allCustomers[indexNextArrival].arrival == t) {
            q.push(allCustomers[indexNextArrival]);
            indexNextArrival++;
        }
        for (int c = 0; c < Cashiers; c++) {
            if (cashierBusyUntil[c] <= t && !q.empty()) {
                Customer cust = q.front();
                q.pop();

                cust.start = t;
                cust.wait = cust.start - cust.arrival;
                cust.depart = cust.start + cust.service;
                cashierBusyUntil[c] = cust.depart;
                finished.push_back(cust);

                // output value
                cout << "Customer #" << cust.id
                     << " - Arrival " << cust.arrival
                     << " - Wait " << cust.wait
                     << " - Service " << cust.service
                     << " - Start " << cust.start
                     << " - Depart " << cust.depart
                     << " (Cashier " << c + 1 << ")\n";
            }
        }
    }

///summarize
    double avgWait = 0.0;
    double avgServ = 0.0;

    for (const auto &cust : finished) {
        avgWait += cust.wait;
        avgServ += cust.service;
    }

    if (!finished.empty()) {
        avgWait /= finished.size();
        avgServ /= finished.size();
    }

    cout << "\nSummary\n";
    cout << "Number of cashiers: " << Cashiers << "\n";
    cout << "Number of customers generated: " << totalCus << "\n";
    cout << "Number of customers served: " << finished.size() << "\n";
    cout << "Average service time: " << avgServ << "\n";
    cout << "Average wait time: " << avgWait << "\n";
    cout << "Customers still in queue at end: " << q.size() << "\n";
    cout << "Customers not yet arrived by end time: "
         << (allCustomers.size() - indexNextArrival) << "\n";

    return 0;
}
