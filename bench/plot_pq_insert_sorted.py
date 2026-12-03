import matplotlib.pyplot as plt
import numpy as np
import csv

titles = set()
data = {}

with open("bench.out", "r") as f:
    d = csv.DictReader(f)
    for row in d:
        title = row["title"]
        items = int(row["items"])
        time = int(row["median time(ns)"])
        if title not in titles:
            titles.add(title)
            data[title] = {}

        data[title][items] = time
    f.close()

def p(t, t1, t2 = None):
    x = []
    y = []
    # t = "PQOnBST mixed insert/extractMin"
    x2 = []
    y2 = []
    # t2 = "PQOnHeap mixed insert/extractMin"
    for k, v in data[t1].items():
        x.append(k)
        y.append(v)
    if t2 is not None:
        for k, v in data[t2].items():
            x2.append(k)
            y2.append(v)

    x = np.array(x)
    plt.plot(x, y, label = t1)
    if t2 is not None:
        x2 = np.array(x2)
        plt.plot(x2, y2, label = t2)

    plt.grid(True, which = 'minor')
    plt.legend()
    plt.title("runtime vs n for " + t)
    plt.xscale('log', base=10)
    plt.yscale('log', base=10)
    plt.axis('scaled')
    # plt.gca().set_aspect('equal')


    plt.xlabel("n")
    plt.ylabel("runtime (ns)")
    plt.show()

p("PQ mixed insert/extractMin", "PQOnBST mixed insert/extractMin",  "PQOnHeap mixed insert/extractMin")
p("PQ random insert", "PQOnBST random insert",  "PQOnHeap random insert")
p("PQ sorted insert", "PQOnBST sorted insert",  "PQOnHeap sorted insert")
p("Ordered Set Sorted Insert", "OrderedSet Sorted Insert")
p("Ordered Set Random Insert", "OrderedSet Random Insert")
p("Ordered Set Contains Heavy", "OrderedSet Contains-heavy")
