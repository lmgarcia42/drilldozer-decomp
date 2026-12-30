# Drill Dozer (USA, V49E) — Verified Decompilation Progress

- **Updated:** 2026-12-30 09:38
- **Full-ROM Check:** `MATCH` (`8388608` bytes, SHA-1 `c1058cc2482b91204100cc8515da99aeb06773f5`)
- **Matched Code:** **362,368 / 1,026,256 bytes (35.310%)** across **78** clean subsystem module(s)

| Module | Source | ROM Range | Bytes | Status |
|---|---|---|---:|---|
| `main_core` | `src/main.c` | `0x0800024C..0x08000508` | 700 | MATCH |
| `irq_dma` | `src/irq_dma.c` | `0x08000508..0x080010F8` | 3,056 | MATCH |
| `dma_heap` | `src/dma_heap.c` | `0x080010F8..0x08002AB8` | 6,592 | MATCH |
| `oam` | `src/oam.c` | `0x08002AB8..0x08002C80` | 456 | MATCH |
| `input` | `src/input.c` | `0x08002C80..0x08002E98` | 536 | MATCH |
| `blit` | `src/blit.c` | `0x08002E98..0x080035E4` | 1,868 | MATCH |
| `window` | `src/window.c` | `0x080035E4..0x08004224` | 3,136 | MATCH |
| `text` | `src/text.c` | `0x08004224..0x080050F4` | 3,792 | MATCH |
| `math_rng` | `src/math_rng.c` | `0x080050F4..0x08005610` | 1,308 | MATCH |
| `sprite_core` | `src/sprite_core.c` | `0x08005610..0x08006BF4` | 5,604 | MATCH |
| `map_layer` | `src/map_layer.c` | `0x08006C48..0x0800896C` | 7,460 | MATCH |
| `map_break_tiles` | `src/map_break_tiles.c` | `0x08008DFC..0x08009138` | 828 | MATCH |
| `map_table_tilemap` | `src/map_table_tilemap.c` | `0x08009138..0x0800969C` | 1,380 | MATCH |
| `game_init` | `src/game_init.c` | `0x0800969C..0x08009878` | 476 | MATCH |
| `game_state` | `src/game_state.c` | `0x08009878..0x0800C428` | 11,184 | MATCH |
| `engine_0c428` | `src/engine_0c428.c` | `0x0800C428..0x0800E508` | 8,416 | MATCH |
| `engine_0e508` | `src/engine_0e508.c` | `0x0800E508..0x0800E9E8` | 1,248 | MATCH |
| `engine_0e9e8` | `src/engine_0e9e8.c` | `0x0800E9E8..0x0800EBDC` | 500 | MATCH |
| `engine_0ec90` | `src/engine_0ec90.c` | `0x0800EC90..0x0800F07C` | 1,004 | MATCH |
| `engine_0f07c` | `src/engine_0f07c.c` | `0x0800F07C..0x08011338` | 8,892 | MATCH |
| `engine_11338` | `src/engine_11338.c` | `0x08011338..0x08011704` | 972 | MATCH |
| `engine_11704` | `src/engine_11704.c` | `0x08011704..0x08011BA8` | 1,188 | MATCH |
| `engine_11ba8` | `src/engine_11ba8.c` | `0x08011BA8..0x08012008` | 1,120 | MATCH |
| `engine_12000` | `src/engine_12000.c` | `0x08012008..0x08016034` | 16,428 | MATCH |
| `player_ctrl` | `src/player_ctrl.c` | `0x08016034..0x08018E94` | 11,872 | MATCH |
| `engine_1a004` | `src/engine_1a004.c` | `0x0801A004..0x0801CF78` | 12,148 | MATCH |
| `engine_1e004` | `src/engine_1e004.c` | `0x0801E004..0x08020700` | 9,980 | MATCH |
| `player_sprites` | `src/player_sprites.c` | `0x08020700..0x08021B98` | 5,272 | MATCH |
| `engine_22050` | `src/engine_22050.c` | `0x08022050..0x080242E0` | 8,848 | MATCH |
| `engine_2704c` | `src/engine_2704c.c` | `0x0802704C..0x0802A568` | 13,596 | MATCH |
| `save` | `src/save.c` | `0x0802C010..0x0802C860` | 2,128 | MATCH |
| `menu` | `src/menu.c` | `0x0802C860..0x0802E3AC` | 6,988 | MATCH |
| `player_move` | `src/player_move.c` | `0x0802E3AC..0x08030684` | 8,920 | MATCH |
| `player_anim` | `src/player_anim.c` | `0x08030684..0x08031054` | 2,512 | MATCH |
| `engine_31054` | `src/engine_31054.c` | `0x08031054..0x080324A4` | 5,200 | MATCH |
| `title_screen` | `src/title_screen.c` | `0x080324A4..0x08033E78` | 6,612 | MATCH |
| `engine_33e78` | `src/engine_33e78.c` | `0x08033E78..0x08034480` | 1,544 | MATCH |
| `engine_36008` | `src/engine_36008.c` | `0x08036008..0x08038678` | 9,840 | MATCH |
| `engine_38678` | `src/engine_38678.c` | `0x08038678..0x0803A6D8` | 8,288 | MATCH |
| `engine_3a6d8` | `src/engine_3a6d8.c` | `0x0803A6D8..0x0803C004` | 6,444 | MATCH |
| `engine_3c004` | `src/engine_3c004.c` | `0x0803C004..0x0803E97C` | 10,616 | MATCH |
| `engine_3e97c` | `src/engine_3e97c.c` | `0x0803E97C..0x0803FA38` | 4,284 | MATCH |
| `engine_3fa38` | `src/engine_3fa38.c` | `0x0803FA38..0x080408A4` | 3,692 | MATCH |
| `engine_408a4` | `src/engine_408a4.c` | `0x080408A4..0x080419B0` | 4,364 | MATCH |
| `engine_419b0` | `src/engine_419b0.c` | `0x080419B0..0x08042018` | 1,640 | MATCH |
| `engine_42018` | `src/engine_42018.c` | `0x08042018..0x08042C34` | 3,100 | MATCH |
| `engine_42c34` | `src/engine_42c34.c` | `0x08042C34..0x0804345C` | 2,088 | MATCH |
| `engine_4345c` | `src/engine_4345c.c` | `0x0804345C..0x08044520` | 4,292 | MATCH |
| `engine_44520` | `src/engine_44520.c` | `0x08044520..0x080451B8` | 3,224 | MATCH |
| `engine_451b8` | `src/engine_451b8.c` | `0x080451B8..0x08046374` | 4,540 | MATCH |
| `engine_46374` | `src/engine_46374.c` | `0x08046374..0x08047A48` | 5,844 | MATCH |
| `engine_47a48` | `src/engine_47a48.c` | `0x08047A48..0x0804804C` | 1,540 | MATCH |
| `engine_4804c` | `src/engine_4804c.c` | `0x0804804C..0x08049710` | 5,828 | MATCH |
| `engine_49710` | `src/engine_49710.c` | `0x08049710..0x0804A710` | 4,096 | MATCH |
| `engine_4a710` | `src/engine_4a710.c` | `0x0804A710..0x0804AFF4` | 2,276 | MATCH |
| `engine_4aff4` | `src/engine_4aff4.c` | `0x0804AFF4..0x0804BB78` | 2,948 | MATCH |
| `engine_4bb78` | `src/engine_4bb78.c` | `0x0804BB78..0x0804CEDC` | 4,964 | MATCH |
| `engine_4cedc` | `src/engine_4cedc.c` | `0x0804CEDC..0x0804D450` | 1,396 | MATCH |
| `engine_4d450` | `src/engine_4d450.c` | `0x0804D450..0x0804E038` | 3,048 | MATCH |
| `engine_4e038` | `src/engine_4e038.c` | `0x0804E038..0x0804EE74` | 3,644 | MATCH |
| `engine_4f130` | `src/engine_4f130.c` | `0x0804F130..0x08050794` | 5,732 | MATCH |
| `engine_50794` | `src/engine_50794.c` | `0x08050794..0x080537B0` | 12,316 | MATCH |
| `engine_537b0` | `src/engine_537b0.c` | `0x080537B0..0x08054070` | 2,240 | MATCH |
| `engine_54070` | `src/engine_54070.c` | `0x08054070..0x080560B0` | 8,256 | MATCH |
| `engine_5a078` | `src/engine_5a078.c` | `0x0805A078..0x0805B9F0` | 6,520 | MATCH |
| `engine_5b9f0` | `src/engine_5b9f0.c` | `0x0805B9F0..0x0805D46C` | 6,780 | MATCH |
| `engine_60144` | `src/engine_60144.c` | `0x08060144..0x0806165C` | 5,400 | MATCH |
| `engine_6165c` | `src/engine_6165c.c` | `0x0806165C..0x080622EC` | 3,216 | MATCH |
| `engine_66104` | `src/engine_66104.c` | `0x08066104..0x0806763C` | 5,432 | MATCH |
| `engine_6763c` | `src/engine_6763c.c` | `0x0806763C..0x08068E0C` | 6,096 | MATCH |
| `input_replay` | `src/input_replay.c` | `0x080C1F44..0x080C204C` | 264 | MATCH |
| `charge_fx` | `src/charge_fx.c` | `0x080C204C..0x080C2CCC` | 3,200 | MATCH |
| `gbp_rumble` | `src/gbp_rumble.c` | `0x080C2CCC..0x080C31FC` | 1,328 | MATCH |
| `rumble_mgr` | `src/rumble_mgr.c` | `0x080C31FC..0x080C376C` | 1,392 | MATCH |
| `m4a` | `src/m4a.c` | `0x080F6E60..0x080F86F0` | 6,288 | MATCH |
| `agb_flash` | `src/agb_flash.c` | `0x080F8750..0x080F8C50` | 1,280 | MATCH |
| `sram_lib` | `src/sram.c` | `0x080F8C50..0x080F8DE4` | 404 | MATCH |
| `rumble` | `src/rumble.c` | `0x080F8DE4..0x080F8FB4` | 464 | MATCH |
