# Arduino Cloud configuration

Original Thing: `PetFeeder_V1`.

![Cloud variable overview](../media/cloud-variables.webp)

| Display name | Identifier used or expected in sketch | Function | Inferred type |
| --- | --- | --- | --- |
| Food_level | `food_level` | Estimated food level | Integer |
| Last_Fed | `last_Fed` | Latest command timestamp | String |
| feed_schedule | `feed_schedule` | Scheduled feeding window | Schedule |
| manual_feed | `manual_feed` | Manual feeding command | Boolean |
| message_log | `message_log` (not referenced directly) | Unused in supplied firmware | String |
| status_light | `status_light` | Activity indicator | Boolean |

Exact declarations, update policies and access permissions are not verified without the generated `thingProperties.h`. The original dashboard and variable list are shown as documentation; no cloud credentials are included.

To reproduce the project, use an Arduino Cloud Thing with the matching generated identifiers and callbacks, associate an UNO R4 WiFi board, and use locally managed Wi-Fi credentials. Obtain the Cloud-generated header and check the exact variable definitions before compiling. Do not commit credentials or private connection identifiers.

## Reading the original dashboard

![Original Hebrew dashboard](../media/cloud-dashboard.webp)

| Position | English reading |
| --- | --- |
| Upper left | Manual feed control |
| Upper right | Activity indicator set by the feeding routine |
| Center | Recurring schedule, including start, duration and repeat interval |
| Lower left | Estimated hopper level (%) |
| Lower right | Date and time recorded when the last feeding command started |
