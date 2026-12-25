products = {
    'id5': {'name': 'Хліб', 'price': 28, 'category': 'food'},
    'id2': {'name': 'Молоко', 'price': 35, 'category': 'food'},
    'id9': {'name': 'Мило', 'price': 42, 'category': 'hygiene'},
    'id1': {'name': 'Яблука', 'price': 55, 'category': 'fruit'},
    'id7': {'name': 'Кава', 'price': 120, 'category': 'drinks'},
}

print("Словник у порядку зростання ключів:\n")

for key in sorted(products.keys()):
    print(key, ":", products[key])