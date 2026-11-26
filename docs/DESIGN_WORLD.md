# Eclipse City — Original World, Story & Characters

> **IP note:** Everything below is **original**. No characters, locations, vehicles,
> missions, dialogue, maps, or UI from any other game are used. Names, districts,
> and the plot are invented for this project (§0, §12, §20.3).

## 1. The city
**Eclipse City** is a fictional coastal metropolis on the bay of **Cresthaven**. Its
identity comes from the friction between a gleaming new waterfront and the older
neighborhoods it displaces. Day and night, the city should feel *lived-in*: lights
switch on at dusk, transit thins after midnight, vendors close, and rain changes how
the streets sound and grip.

### Districts (§3.1) — each with a distinct palette, density, and lighting
| Tag | District | Feel |
|---|---|---|
| `EC.District.CBD` | **Meridian Core** | Glass towers, plazas, busy by day, empty at night. |
| `EC.District.Residential` | **Old Ashbury** | Brick townhouses, local shops, aging infrastructure. |
| `EC.District.Commercial` | **Market Row** | Malls, supermarkets, neon-but-restrained signage. |
| `EC.District.Industrial` | **Foundry Flats** | Warehouses, rail, freight, coastal utility. |
| `EC.District.Waterfront` | **Meridian Quay** | The contested redevelopment: docks → luxury promenade. |
| `EC.District.Suburbs` | **Cedar Heights** | Quiet streets, gardens, low traffic. |

The **vertical slice** (§3.2) is a ~800 m explorable block spanning Old Ashbury's
high street into the edge of Meridian Quay, with one landmark (the half-built
**Quay Pavilion**) the player can enter.

## 2. Story (§12.1) — "Echoes at the Waterfront"
The protagonist, **Theo Vance**, returns to Eclipse City after six years away to
settle a family estate and rebuild a life. An old friend, investigative journalist
**Mara Okonkwo**, has gone silent days after privately telling Theo she found
"something in the Quay land surveys that doesn't add up." Theo's first missions
trace her last steps, meet the people who last saw her, and uncover a pattern of
relocated tenants, altered public records, and a redevelopment deal that benefits a
small circle of officials and a private developer.

Themes: friendship, trust, ambition, community, responsibility, and conflicting
interests. The tension is **procedural and personal**, not cartoonish villainy
(§12.4). Choices (e.g. whether to publish Mara's notes, or to protect a witness)
set story flags that change who will talk to Theo and which side missions open.

## 3. Characters (§12.2–12.3)
| Role | Name | Arc |
|---|---|---|
| Protagonist | **Theo Vance** | Returning local; cautious, observant, learns the city changed under him. |
| Disappeared friend | **Mara Okonkwo** | Tenacious journalist; the mystery's center. |
| Contact | **Imani Cole** | Barista at *The Tideline*; Mara's last known confidant. |
| Honest official | **Officer Pell** | Beat cop who noticed the tenant relocations. |
| Historian | **Dr. Sasha Lindqvist** | Documents the city's development history. |
| Antagonist (nuanced) | **Councilman Halvard Brandt** | Backs the Quay deal; believes he's saving the city. |
| Antagonist (obstacle) | **Dax Renaldo** | Private-security chief hired by the developer; protects interests, not people. |

Each important NPC has a `UECNPCProfile` (name, role, home/work tags, schedule,
dialogue ID, conflict) and a `UECNPCMemoryComponent` (emotion, relationships,
bounded memory). Background pedestrians are Mass crowd members (§9.2) — never given
full profiles.

## 4. Introductory mission (§13.3) — "Echoes at the Waterfront"
1. Receive Mara's last voice message (phone, on game start).
2. Travel to Old Ashbury / The Tideline.
3. Locate Imani; contextual conversation.
4. Receive the investigation objective: *find Mara's drop site at the Quay*.
5. Drive (or walk) to Meridian Quay.
6. Examine the clue (a locked locker + survey document) — interaction.
7. Return to Imani; make a **meaningful choice** (protect the witness vs. go public).
8. Mission completes; story flags set; a side thread with Officer Pell opens.

All states update via `UEC_MissionManagerSubsystem`; the player can finish without
editing variables (§13.3).
