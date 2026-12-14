# Arduino Cloud setup

The Thing in Arduino Cloud is called `PetFeeder_V1`.

![Cloud variables](../media/cloud-variables.webp)

## Variables

| Variable | Type | Access | What it does |
| --- | --- | --- | --- |
| `manual_feed` | `bool` | Read/write | Feed button on the dashboard |
| `feed_schedule` | `CloudSchedule` | Read/write | Daily feeding schedule |
| `food_level` | `int` | Read | Food level in % |
| `last_Fed` | `String` | Read | Time of the last feed |
| `status_light` | `bool` | Read | On while the motor is feeding |
| `message_log` | `String` | Read | Not used in the final code |

All variables update on change. They are defined in [thingProperties.h](../firmware/AutoPet/thingProperties.h), which has no Wi-Fi passwords or device keys in it.

## Dashboard

The dashboard is in Hebrew:

![Dashboard](../media/cloud-dashboard.webp)

- Top left: feed button
- Top right: light that is on while feeding
- Middle: schedule (start time, duration, repeat)
- Bottom left: food level gauge
- Bottom right: date and time of the last feed
