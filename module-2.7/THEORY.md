# Теорія — мініпроєкт «Світлофор»

Мініпроєкт закріплює event-driven design: outputs визначаються поточним
станом, а one-shot timer створює подію переходу.

```text
RED → RED_YELLOW → GREEN → BLINK_GREEN → YELLOW → RED
```

## FSM

Кожен стан має:

- однозначний набір сигналів LED;
- duration або умову завершення;
- дозволений next state;
- entry action, яка налаштовує outputs і timer.

Timer callback не повинен містити всю бізнес-логіку. Він передає event,
а state transition виконується у контрольованому context.

## Safety

- після reset система переходить у визначений safe state;
- неможливі комбінації LED не з'являються між записами;
- timer event має generation/token, якщо старий callback може прийти
  після зміни state;
- hardware output polarity документується;
- для кількох traffic directions додають interlock і all-red interval.

Мініпроєкт LMS не містить окремого теоретичного блоку; цей конспект
описує архітектуру наявної практичної реалізації.
