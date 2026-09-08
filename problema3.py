import pulp

def exercicio3():
    model = pulp.LpProblem("Lucro", pulp.LpMaximize)

    #variavies
    x1 = pulp.LpVariable("T1", lowBound=0, cat= "Continuous")
    x2 = pulp.LpVariable("T2", lowBound=0, cat= "Continuous")
    x3 = pulp.LpVariable("T3", lowBound=0, cat= "Continuous")
    x4 = pulp.LpVariable("T4", lowBound=0, cat= "Continuous")

    #função objetiva
    model += 40*x1 + 32*x2 + 35*x3 + 36*x4

    #restrições
    model += 1*x1 + 1.5*x2 + 0.75*x3 + 1.25*x4 <= 650
    model += 2*x1 + 1.5*x2 + 2.5*x3 + 1.5*x4 <= 700
    model += 1.5*x1 + 1.25*x2 + 1.25*x3 + 1.5*x4 <= 700

    model.solve()

    print("X2 = ", x1.value())
    print("X3 = ", x2.value())
    print("X4 = ", x3.value())
    print("X1 = ", x4.value())
    print(f"Lucro = R${pulp.value(model.objective):.2f}")

exercicio3()
