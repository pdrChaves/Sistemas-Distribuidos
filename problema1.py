import pulp
def exercicio1():
    model = pulp.LpProblem("Custo", pulp.LpMinimize) #problemas de valores minimo
    # model = pulp.LpProblem("Lucro",pulp.LpMaximize) se fosse problemas envolvendo valores maximos

    veiculoA = pulp.LpVariable("x1",lowBound=0, cat="Integer")
    veiculoB = pulp.LpVariable("x2", lowBound=50, cat="Integer")
    veiculoC = pulp.LpVariable("x3", lowBound=0, upBound=100, cat="Integer")

    model += veiculoA*1000 + veiculoB*2000 + veiculoC*3000

    model += veiculoA*0.1 + veiculoB*0.2 + veiculoC*0.1<=240 #turno 1
    model += veiculoA*0.2 + veiculoB*0.3 + veiculoC*0.3<=200 #turno 2 

    model.solve()

    print("Veiculo A = ", veiculoA.value())
    print("Veiculo B = ", veiculoB.value())
    print("Veiculo C = ", veiculoC.value())
    print(f"Custo = R${pulp.value(model.objective):.2f}")

exercicio1()

