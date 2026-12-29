# The plug between the back panel and the body

Closing the back panel makes the connection. No loose wires cross the inside, and the panel comes off easily.

![Left: plug, flat cable and board on the panel. Right: bridge with the box header in the body](../print/contacts.png)

**Not tried with real parts yet.** The sizes come from drawings of the standard parts, and copies can differ. Print `5_contact_bridge.stl` first and try the box header in it, then print the panel.

## Parts
- **Plug FC-10P**, 2 x 5 contacts, 2.54 mm, without the strain relief clip. Drawing: 17.38 x 6.0 mm, about 10.4 mm high when closed. Heights from 9 to 11 mm fit
- **Flat cable**, 10 wires, 28 AWG, 1.27 mm spacing, about 10 cm
- **Box header** 2 x 5, 2.54 mm, straight. Drawing: 20.36 x 8.75 mm
- **`5_contact_bridge.stl`**, prints flat without supports

The slot of the box header and the key of the plug point **up**, so the panel cannot go on the wrong way round. Both lean by about 4 degrees on purpose, because the panel swings shut in an arc.

## Contacts
Wire 1 is the red edge of the cable.

| Wires | Use |
|---|---|
| 1, 2, 3 | 5V |
| 4, 5, 6, 7 | G |
| 8 | pin 5, eyes |
| 9 | pin 6, one LED seat |
| 10 | pin 7, the other LED seat |

- All LEDs white at full take about 1.8 A. That is 0.6 A in each of the three 5V wires. The current is calculated, not measured with this cable.
- On the solder side of the box header the order of the pins is mirrored. Plug the cable in by hand first, then find each pin with the beeper of a multimeter and mark it.
- Check that 5V and G are not joined before you switch it on for the first time.

## Building it in
1. Press the cable into the plug, flat in a vise. Leave the clip off.
2. Put the plug into its holder on the panel, with a drop of glue at each end. Lead the cable under the two small bridges. Split the end of the cable below the second bridge: the 5V and G wires pass the lip of the ESP seat on one side, the three signal wires on the other, each on the side where its pins are. **No wire over the middle of the lip:** the Wi-Fi antenna sits there. Solder it to the ESP.
3. Cut the solder pins of the box header to about 2 mm. Solder the wires of the body to them and lead them along the arms of the contact bridge.
4. Glue in the contact bridge. No measuring: slide it in from the wall side and push it **up** until both round notches touch the two screw posts. Its thick ends are then almost level with the front of the posts. Tape it and let the glue set.
5. Line up the box header by gluing: push it onto the plug on the panel, put a little slow glue (epoxy) into the frame of the bridge, close the panel with its screws and let it set. Keep the glue away from the mouth of the box header.
6. Open and close the panel a few times. It must go without force.

The purple disc in the picture is a place for a later extra. Leave it empty.
