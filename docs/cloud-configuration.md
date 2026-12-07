# Arduino Cloud configuration

Arduino Cloud Thing: `PetFeeder_V1`.

![Cloud variable overview](../media/cloud-variables.webp)

| Display name | Identifier used or expected in sketch | Function | Inferred type |
| --- | --- | --- | --- |
| Food_level | `food_level` | Estimated food level | Integer |
| Last_Fed | `last_Fed` | Latest command timestamp | String |
| feed_schedule | `feed_schedule` | Scheduled feeding window | Schedule |
| manual_feed | `manual_feed` | Manual feeding command | Boolean |
| message_log | `message_log` (not referenced directly) | Unused in supplied firmware | String |
| status_light | `status_light` | Activity indicator | Boolean |

The sketch depends on the generated `thingProperties.h`. To build it, use the header from the original Thing and keep network credentials local. The exact variable declarations, permissions and update policies must be checked against that header.

## Reading the original dashboard

![Original Hebrew dashboard](../media/cloud-dashboard.webp)

| Position | Dashboard function |
| --- | --- |
| Upper left | Manual feed control |
| Upper right | Activity indicator set by the feeding routine |
| Center | Recurring schedule, including start, duration and repeat interval |
| Lower left | Estimated hopper level (%) |
| Lower right | Date and time recorded when the last feeding command started |
