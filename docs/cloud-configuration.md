# Arduino Cloud configuration

Arduino Cloud Thing: `PetFeeder_V1`.

![Cloud variable overview](../media/cloud-variables.webp)

All six variables in the [Cloud configuration header](../firmware/AutoPet/thingProperties.h) use the `ON_CHANGE` update policy.

| Variable | Type | Cloud access | Role in the sketch |
| --- | --- | --- | --- |
| `food_level` | `int` | Read | Estimated hopper level |
| `last_Fed` | `String` | Read | Time of the most recent feeding command |
| `feed_schedule` | `CloudSchedule` | Read/write | The loop checks whether the schedule is active. The registered change callback is empty. |
| `manual_feed` | `bool` | Read/write | A true value triggers the manual feeding callback. |
| `status_light` | `bool` | Read | Feeding routine activity |
| `message_log` | `String` | Read | Registered with no callback. The sketch never writes a message. |

The header configures Wi-Fi provisioning with BLE and serial agents and a key-value store. It contains no network or device credentials.

## Reading the original dashboard

![Original Hebrew dashboard](../media/cloud-dashboard.webp)

| Position | Dashboard function |
| --- | --- |
| Upper left | Manual feed control |
| Upper right | Activity indicator set by the feeding routine |
| Center | Recurring schedule, including start, duration and repeat interval |
| Lower left | Estimated hopper level (%) |
| Lower right | Date and time recorded when the last feeding command started |
