# Розв'язки задач на діаграми

## Задача 11.2

```mermaid
classDiagram
    class Product {
        +name
        -price
    }
    class OrderLine {
        +product: Product
        +qty: int
        +cost()
    }
    class Order {
        +customer: Customer
        -lines: list
        +add(product, qty)
        +pay(payment: Payment)
    }
    class Customer {
        +name
        +orders: list
    }
    class Payment {
        <<abstract>>
        +charge(amount)*
    }
    class CardPayment {
        +charge(amount)
    }
    class CashPayment {
        +charge(amount)
    }

    Order "1" *-- "*" OrderLine : створює
    OrderLine "*" --> "1" Product
    Customer "1" o-- "*" Order : orders
    Order "*" --> "1" Customer : customer
    Order ..> Payment : pay()
    Payment <|-- CardPayment
    Payment <|-- CashPayment
```

Пояснення:

- `Order *-- OrderLine`: Композиція, замовлення саме створює рядки
  і без нього вони не існують.
- `OrderLine --> Product`: Асоціація, товар існує окремо від рядка.
- `Customer` та `Order` зберігають посилання один на одного.
- `Order ..> Payment`: залежність, оплата передається лише як параметр.
- `price` приватний, бо в коді це атрибут `_price`.

## Задача 11.3

```mermaid
sequenceDiagram
    actor User
    participant Service as OrderService
    participant Repo as Repository
    participant Gateway as PaymentGateway
    participant Notifier

    User->>Service: place(order)
    Service->>Repo: save(order)
    Service->>Gateway: charge(order.total)
    alt оплата успішна
        Gateway-->>Service: success
        Service->>Notifier: send(user, message)
        Service-->>User: замовлення оформлено
    else відмова в оплаті
        Gateway-->>Service: declined
        Service->>Repo: cancel(order)
        Service-->>User: замовлення скасовано
    end
```
