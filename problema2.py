import pulp

def problema2():
    model = pulp.LpProblem("custo/lucro", pulp.LpMaximize)

    #variaveis
    trigo = pulp.LpVariable("x1", upBound=10, cat="Continuous")
    milho = pulp.LpVariable("x2", upBound=8, cat="Continuous")

    #funão objetiva
    model += trigo*60 + milho*50

    #restrições
    model += trigo*150 + milho*100 <= 1500
    model += trigo + milho <=12
    model += trigo <= 10
    model += milho <= 8

    model.solve()

    print("Trigo: ", trigo.value())
    print("Milho: ", milho.value())
    print(f"Lucro = R${pulp.value(model.objective):.2f}")

problema2()