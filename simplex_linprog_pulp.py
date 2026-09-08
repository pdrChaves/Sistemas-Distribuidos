import pulp

def prob1():
    # Definição do tipo de problema (MAX ou MIN)
    #model = pulp.LpProblem("Lucro", pulp.LpMaximize)
    model = pulp.LpProblem("Custo", pulp.LpMinimize)
    
    # Definição do tipo de variáveis inteiras
    #   pulp.LpVariable(nome, lowBound, upBound, cat)
    #     lowBound → valor mínimo
    #     upBound → valor máximo
    #     cat → tipo (Continuous, Integer, Binary)
    x1 = pulp.LpVariable('x1', lowBound=0, cat='Integer')
    x2 = pulp.LpVariable('x2', lowBound=50, cat='Integer')
    x3 = pulp.LpVariable('x3', lowBound=0, upBound=100, cat='Integer')
    
    # Definição da função objetivo
    model += 1000*x1 + 2000*x2  + 3000*x3 
    
    # Definição da restrições
    model += 0.1*x1 + 0.2*x2 + 0.1*x3 <= 240
    model += 0.2*x1 + 0.3*x2 + 0.3*x3 <= 200

    # Aplicando a otimização
    model.solve()
    
    print("x1 =", x1.value())
    print("x2 =", x2.value())
    print("x3 =", x3.value())

    print(f"Custo: R${pulp.value(model.objective):.2f}")

prob1()