# The plug between the back panel and the body

Closing the back panel makes the connection. No loose wires cross the inside, and the panel comes off easily.

![Left: plug, flat cable and board on the panel. Right: bridge with the box header in the body](../print/contacts.png)

**Not tried with real parts yet.** The sizes come from drawings of the standard parts, and copies can differ. Print `5_contact_bridge.stl` first and try the box header in it, then print the panel.

## Parts
- **Plug FC-10P**, 2 x 5 contacts, 2.54 mm, without the strain relief clip. Drawing: 17.38 x 6.0 mm, about 10.4 mm high when closed. Heights from 9 to 11 mm fit
- **Flat cable**, 10 wires, 28 AWG, 1.27 mm spacing, about 12 cm
- **Box header** 2 x 5, 2.54 mm, straight. Drawing: 20.36 x 8.75 mm
- **`5_contact_bridge.stl`**, prints flat without supports

The slot of the box header and the key of the plug point **up**, so the panel cannot go on the wrong way round. Both lean by about 4 degrees on purpose, because the panel swings shut in an arc.

## Contacts
**Count from the red edge:** the red wire is 1, the other edge is 10. Wire 4 is not used: count it too, but do not strip or solder its end.

| Wires | Use |
|---|---|
| 1, 2, 3 | 5V |
| 4 | not used |
| 5, 6, 7 | G |
| 8 | pin 5, eyes |
| 9 | pin 6, one LED seat |
| 10 | pin 7, the other LED seat |

- **Three cables of three wires** go from the box header to the LEDs. LED seat on pin 6: contacts 1, 5, 9. LED seat on pin 7: 2, 6, 10. Eyes: 3, 7, 8.
- With all LEDs white at full, one contact of an LED seat carries about 0.84 A. Such a contact is made for 1 A. The current is calculated, not measured: feel the plug after a long bright test, it must not get hot.
- On the solder side of the box header the order of the pins is mirrored. Plug the cable in by hand first, then find each pin with the beeper of a multimeter and mark it.
- Check that 5V and G are not joined before you switch it on for the first time.

## Building it in
![Left: the open body from behind, with the bridge, the box header, the LED seats and the three cables. Right: the solder side of the box header with the numbers of its ten contacts](../guide/body.png)

The numbers on the right follow the usual order of such a box header. They were not compared with a real part: the beeper wins over the picture.

1. Press the cable into the plug, flat in a vise. Leave the clip off.
2. Put the plug into its holder on the panel, with a drop of glue at each end. Lead the cable under the two small bridges. Below the second bridge split the end of the cable: the 5V and G wires in one group, the three signal wires in the other. **The two groups cross there**, as in the picture. Then lead them **around the ESP seat**, one group on each side, and in to their pins from the side. **Keep all wires away from the lip:** the Wi-Fi antenna sits under it, and metal beside it can stop the Wi-Fi. Pins 20, 21 and 0 next to it stay empty. Twist the three 5V wires into one end, solder it and cover it with heat shrink tube, and do the same with the three G wires. Solder them to the ESP.
3. Cut the solder pins of the box header to about 2 mm. Solder the three cables of the body to them. **Keep the middle of the head free: the light for the beams above the head crosses there.** Bend all wires flat against the back of the box header and lead them out to both sides, along the arms of the bridge to the screw posts. From there go forward along the outer wall of the head. Then lead the two LED cables down the front wall between the two LED seats and solder them to the lower end of the strips. Fix the wires with small drops of glue. Cut the wires for the LED seats 18 cm long, for the first eye 10 cm, between the two eyes 6 cm.
4. Glue in the contact bridge. No measuring: slide it in from the wall side and push it **up** until both round notches touch the two screw posts. Its thick ends are then almost level with the front of the posts. Tape it and let the glue set.
5. Line up the box header by gluing: push it onto the plug on the panel, put a little slow glue (epoxy) into the frame of the bridge, close the panel with its screws and let it set. Keep the glue away from the mouth of the box header.
6. Open and close the panel a few times. It must go without force.

The four small walls beside the cable are a place for a later extra. Leave them empty.
