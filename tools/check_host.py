#!/usr/bin/env python3
"""Run available source/logic checks without installing dependencies."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile
import json
import gzip
import hashlib
import re

ROOT = Path(__file__).resolve().parents[1]

def run(args):
    subprocess.run(args,cwd=ROOT,check=True)

def offline_assets():
    assets=json.loads((ROOT/"phone-ui/assets/manifest.json").read_text())
    ini=(ROOT/"platformio.ini").read_text()
    server=(ROOT/"src/phone_service.cpp").read_text()
    css=(ROOT/"phone-ui/style.css").read_text()
    html=(ROOT/"phone-ui/index.html").read_text()
    for url,entry in assets.items():
        raw=(ROOT/entry["file"]).read_bytes()
        assert len(raw)==entry["bytes"] and hashlib.sha256(raw).hexdigest()==entry["sha256"],url
        if "source_file" in entry:
            assert hashlib.sha256((ROOT/entry["source_file"]).read_bytes()).hexdigest()==entry["source_sha256"],url
        assert 'server.on("'+url+'"' in server,url
        if entry.get("storage")=="sd":
            assert entry["file"] not in ini and entry["sd_path"] in server,url
        else:
            assert entry["file"] in ini,url
        if entry["encoding"]=="gzip":
            decoded=gzip.decompress(raw)
            assert decoded[:4]==b"\x00\x01\x00\x00" and hashlib.sha256(decoded).hexdigest()==entry["decoded_sha256"],url
        elif entry["mime"]=="image/png":
            assert raw.startswith(b"\x89PNG\r\n\x1a\n"),url
        elif entry["mime"]=="image/webp":
            assert raw[:4]==b"RIFF" and raw[8:12]==b"WEBP",url
    assert not re.search(r'(?:url\([\"\x27]?|(?:src|href)=[\"\x27])https?://',css+html)
    assert all(url.split("?")[0] in assets for url in re.findall(r'url\([\"\x27]?(/assets/[^)\"\x27]+)',css))
    for name in ("room.js","ui.js","board.js","session.js","client-identity.js","combat.js","camera.js","pregame.js","app.js","board.css","style.css"):
        assert "phone-ui/"+name in ini and "/"+name in html,name
    print("Offline assets: image/font hashes, gzip decoding, embedded paths and local URLs passed",flush=True)
    for name in ("trial-panel.js","world-layer.js","trial-panel.css","talents.js","equipment.js"):
        assert "phone-ui/"+name in ini and "/"+name in html,name

def main():
    offline_assets()
    compiler=shutil.which(os.environ.get("CXX","c++"))
    node=shutil.which("node")
    if not compiler or not node:
        raise SystemExit("Bestaande C++-compiler en Node zijn nodig voor de hostchecks. Er wordt niets geinstalleerd.")
    with tempfile.TemporaryDirectory(prefix="mr-rpg-host-") as temporary:
        api_snapshot=Path(temporary)/"phone_session.json"
        combat_snapshot=Path(temporary)/"combat.json"
        solo_snapshot=Path(temporary)/"solo.json"
        boss_snapshot=Path(temporary)/"boss.json"
        brakk_snapshot=Path(temporary)/"brakk.json"
        lab_snapshot=Path(temporary)/"test_lab.json"
        bar_snapshot=Path(temporary)/"skill_bar.json"
        range_snapshot=Path(temporary)/"range.json"
        xp_snapshot=Path(temporary)/"xp.json"
        talents_snapshot=Path(temporary)/"talents.json"
        warrior_snapshot=Path(temporary)/"warrior"
        grind_snapshot=Path(temporary)/"grind.json"
        instruction_snapshot=Path(temporary)/"instruction.json"
        equipment_snapshot=Path(temporary)/"equipment.json"
        weapons_snapshot=Path(temporary)/"weapons.json"
        dungeon_snapshot=Path(temporary)/"dungeon.json"
        audio_setup_snapshot=Path(temporary)/"audio_setup.json"
        state_stream_snapshot=Path(temporary)/"state_stream"
        narration_skip_snapshot=Path(temporary)/"narration_skip"
        sandbox_snapshot=Path(temporary)/"sandbox"
        readback_snapshot=Path(temporary)/"training_readback"
        dawn_progression_snapshot=Path(temporary)/"dawn_progression"
        multiphone_snapshot=Path(temporary)/"multiphone"
        sandbox_levels_snapshot=Path(temporary)/"sandbox_levels"
        sandbox_weapons_snapshot=Path(temporary)/"sandbox_weapons"
        venom_snapshot=Path(temporary)/"venom"
        burrow_snapshot=Path(temporary)/"burrow"
        rules=["src/dungeon_definition.cpp","src/bord.cpp","src/room_definition.cpp","src/combat_profile.cpp","src/combat_rules.cpp","src/trial_skills.cpp","src/brakk_rules.cpp","src/equipment.cpp","src/loot.cpp"]
        engine=[*rules,"src/dungeon_combat.cpp","src/dungeon_ai.cpp","src/dawnweaver.cpp","src/piece_binding.cpp","src/combat_engine.cpp","src/combat_skills.cpp","src/brakk_skills.cpp","src/brakk_talents.cpp","src/boss_ai.cpp","src/combat_equipment.cpp","src/bow_attack.cpp","src/sandbox_engine.cpp","src/hive_combat.cpp","src/burrower_combat.cpp"]
        trial=[*engine,"src/dungeon_run.cpp","src/dungeon_interaction.cpp","src/dungeon_narration.cpp","src/game_session.cpp","src/combat_trial.cpp","src/sandbox.cpp"]
        phone=[*trial,"src/dungeon_http.cpp","src/dungeon_feedback.cpp","src/phone_http.cpp","src/combat_http.cpp","src/skill_http.cpp","src/combat_feedback.cpp","src/trial_feedback.cpp","src/phone_service.cpp","src/quick_trial.cpp","src/sd_service.cpp","src/sd_http.cpp","src/sandbox_http.cpp","src/hive_http.cpp"]
        sound=str(Path(temporary)/"audio_sound")
        run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror","-Itest/support/audio","-Itest/support/web","-Itest/support","-Iinclude","src/audio_test.cpp","src/attack_audio.cpp","src/audio_mixer.cpp","src/sd_service.cpp","test/audio_sound_test.cpp","-o",sound])
        run([sound])
        attack_sound=str(Path(temporary)/"attack_audio")
        run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror","-Itest/support/audio","-Itest/support/web","-Itest/support","-Iinclude","src/audio_test.cpp","src/attack_audio.cpp","src/audio_mixer.cpp","src/sd_service.cpp","test/attack_audio_test.cpp","-o",attack_sound])
        run([attack_sound])
        dungeon_sound=str(Path(temporary)/"dungeon_audio")
        run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror","-Itest/support/audio","-Itest/support/web","-Itest/support","-Iinclude","src/audio_test.cpp","src/attack_audio.cpp","src/audio_mixer.cpp","src/sd_service.cpp","test/dungeon_audio_test.cpp","-o",dungeon_sound])
        run([dungeon_sound])
        dawn_sound=str(Path(temporary)/"dawnweaver_audio")
        run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror","-Itest/support/audio","-Itest/support/web","-Itest/support","-Iinclude","src/audio_test.cpp","src/attack_audio.cpp","src/audio_mixer.cpp","src/sd_service.cpp","test/dawnweaver_audio_test.cpp","-o",dawn_sound])
        run([dawn_sound])
        heartbeat_sound=str(Path(temporary)/"mending_heartbeat_audio")
        run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror","-Itest/support/audio","-Itest/support/web","-Itest/support","-Iinclude","src/audio_test.cpp","src/attack_audio.cpp","src/audio_mixer.cpp","src/sd_service.cpp","test/mending_heartbeat_audio_test.cpp","-o",heartbeat_sound])
        run([heartbeat_sound])
        mixer=str(Path(temporary)/"audio_mixer")
        run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror","-Iinclude","src/audio_mixer.cpp","test/audio_mixer_test.cpp","-o",mixer])
        run([mixer])
        for name,sources in [
            ("sorting_room",[*trial,"test/sorting_room_test.cpp"]),
            ("sorting_food",[*trial,"test/sorting_food_test.cpp"]),
            ("dawnweaver",[*engine,"src/brakk_feedback.cpp","test/dawnweaver_test.cpp"]),
            ("dawn_timing",[*engine,"src/brakk_feedback.cpp","test/dawn_timing_test.cpp"]),
            ("dawn_progression",[*engine,"test/dawn_progression_test.cpp"]),
            ("dungeon_geometry",[*rules,"test/dungeon_geometry_test.cpp"]),
            ("dungeon_flow",[*engine,"test/dungeon_flow_test.cpp"]),
            ("dungeon_enemy",[*engine,"test/dungeon_enemy_test.cpp"]),
            ("dungeon_actions",[*engine,"src/brakk_feedback.cpp","test/dungeon_actions_test.cpp"]),
            ("dungeon_run",[*trial,"test/dungeon_run_test.cpp"]),
            ("dungeon_feedback",[*trial,"src/combat_feedback.cpp","src/trial_feedback.cpp","src/dungeon_feedback.cpp","test/dungeon_feedback_test.cpp"]),
            ("sorting_http",[*phone,"test/sorting_http_test.cpp"]),
            ("dawnweaver_http",[*phone,"test/dawnweaver_http_test.cpp"]),
            ("dawn_progression_http",[*phone,"test/dawn_progression_http_test.cpp"]),
            ("multiphone_http",[*phone,"test/multiphone_http_test.cpp"]),
            ("dungeon_http",[*phone,"test/dungeon_http_test.cpp"]),
            ("state_stream_http",[*phone,"test/state_stream_http_test.cpp"]),
            ("narration_skip_http",[*phone,"test/narration_skip_http_test.cpp"]),
            ("sandbox",[*trial,"test/sandbox_test.cpp"]),
            ("training_dummy",[*trial,"test/training_dummy_test.cpp"]),
            ("sandbox_parity",[*trial,"test/sandbox_parity_test.cpp"]),
            ("warrior_progression",[*trial,"test/warrior_progression_test.cpp"]),
            ("warrior_stats",[*engine,"test/warrior_stats_test.cpp"]),
            ("warrior_http",[*phone,"test/warrior_http_test.cpp"]),
            ("sandbox_http",[*phone,"test/sandbox_http_test.cpp"]),
            ("training_readback_http",[*phone,"test/training_readback_http_test.cpp"]),
            ("sandbox_levels_http",[*phone,"test/sandbox_levels_http_test.cpp"]),
            ("sandbox_level_effects",[*trial,"test/sandbox_level_effects_test.cpp"]),
            ("sandbox_weapons_http",[*phone,"test/sandbox_weapons_http_test.cpp"]),
            ("venomweaver_http",[*phone,"test/venomweaver_http_test.cpp"]),
            ("hive_combat",[*trial,"test/hive_combat_test.cpp"]),
            ("burrower",[*trial,"test/burrower_test.cpp"]),
            ("burrower_http",[*phone,"test/burrower_http_test.cpp"]),
            ("dungeon_context",[*trial,"test/dungeon_context_test.cpp"]),
            ("dungeon_narration",[*trial,"test/dungeon_narration_test.cpp"]),
            ("dungeon_narration_http",[*phone,"test/dungeon_narration_http_test.cpp"]),
            ("dungeon_world_http",[*phone,"test/dungeon_world_http_test.cpp"]),
            ("dungeon_acceptance",[*phone,"test/dungeon_acceptance_test.cpp"]),
            ("dungeon_edge",[*trial,"test/dungeon_edge_test.cpp"]),
            ("physical_core",["src/physical_core.cpp","test/physical_core_test.cpp"]),
            ("calibration_store",["src/physical_core.cpp","src/calibration_store.cpp","test/calibration_store_test.cpp"]),
            ("tile_corrections",["src/tile_corrections.cpp","test/tile_corrections_test.cpp"]),
            ("board_corrections",["src/physical_core.cpp","src/tile_corrections.cpp","src/board_service.cpp","test/board_corrections_test.cpp"]),
            ("game_session",["src/piece_binding.cpp","src/game_session.cpp","test/game_session_test.cpp"]),
            ("character_progress",["test/character_progress_test.cpp"]),
            ("equipment",["src/equipment.cpp","test/equipment_test.cpp"]),
            ("weapons_equipment",["src/equipment.cpp","test/weapons_equipment_test.cpp"]),
            ("potion_engine",[*engine,"test/potion_engine_test.cpp"]),
            ("bow_attack",[*engine,"src/brakk_feedback.cpp","test/bow_attack_test.cpp"]),
            ("bow_guards",[*engine,"test/bow_guards_test.cpp"]),
            ("weapons_http",[*phone,"test/weapons_http_test.cpp"]),
            ("loot",["src/equipment.cpp","src/loot.cpp","test/loot_test.cpp"]),
            ("equipment_http",[*phone,"test/equipment_http_test.cpp"]),
            ("loot_trial",[*trial,"src/quick_trial.cpp","test/loot_trial_test.cpp"]),
            ("lobby",["src/piece_binding.cpp","src/game_session.cpp","test/lobby_test.cpp"]),
            ("party_selection",["src/piece_binding.cpp","src/game_session.cpp","test/party_selection_test.cpp"]),
            ("combat_rules",[*rules,"test/combat_rules_test.cpp"]),
            ("damage_events",[*engine,"test/damage_events_test.cpp"]),
            ("combat_engine",[*engine,"test/combat_engine_test.cpp"]),
            ("room_definition",[*engine,"test/room_definition_test.cpp"]),
            ("multi_enemy",[*engine,"test/multi_enemy_test.cpp"]),
            ("combat_trial",[*trial,"test/combat_trial_test.cpp"]),
            ("mob_encounter",[*trial,"test/mob_encounter_test.cpp"]),
            ("combat_feedback",[*engine,"src/physical_core.cpp","src/tile_corrections.cpp","src/board_service.cpp","src/combat_feedback.cpp","src/trial_feedback.cpp","test/combat_feedback_test.cpp"]),
            ("trial_skill_rules",[*rules,"test/trial_skill_rules_test.cpp"]),
            ("brakk_rules",[*rules,"test/brakk_rules_test.cpp"]),
            ("brakk_progression",[*engine,"src/combat_feedback.cpp","src/trial_feedback.cpp","test/brakk_progression_test.cpp"]),
            ("brakk_test_lab_http",[*phone,"test/brakk_test_lab_http_test.cpp"]),
            ("brakk_xp_http",[*phone,"test/brakk_xp_http_test.cpp"]),
            ("talent_http",[*phone,"test/talent_http_test.cpp"]),
            ("grind_http",[*phone,"test/grind_http_test.cpp"]),
            ("enemy_instruction_http",[*phone,"test/enemy_instruction_http_test.cpp"]),
            ("enemy_feedback",[*trial,"src/combat_feedback.cpp","src/trial_feedback.cpp","test/enemy_feedback_test.cpp"]),
            ("brakk_talents",[*engine,"test/brakk_talents_test.cpp"]),
            ("brakk_breach_freedom",[*engine,"test/brakk_breach_freedom_test.cpp"]),
            ("brakk_area",[*engine,"src/combat_feedback.cpp","src/trial_feedback.cpp","test/brakk_area_test.cpp"]),
            ("brakk_range_http",[*phone,"test/brakk_range_http_test.cpp"]),
            ("brakk_skill_bar_http",[*phone,"test/brakk_skill_bar_http_test.cpp"]),
            ("brakk_progression_http",[*phone,"test/brakk_progression_http_test.cpp"]),
            ("brakk_engine",[*engine,"src/combat_feedback.cpp","src/trial_feedback.cpp","test/brakk_engine_test.cpp"]),
            ("brakk_http",[*phone,"test/brakk_http_test.cpp"]),
            ("audio_http",[*phone,"test/audio_http_test.cpp"]),
            ("trial_v2_rules",[*rules,"test/trial_v2_rules_test.cpp"]),
            ("trial_v2_engine",[*engine,"test/trial_v2_engine_test.cpp"]),
            ("quick_trial",[*trial,"src/quick_trial.cpp","test/quick_trial_test.cpp"]),
            ("boss_trial",[*engine,"test/boss_trial_test.cpp"]),
            ("trial_feedback",[*engine,"src/combat_feedback.cpp","src/trial_feedback.cpp","test/trial_feedback_test.cpp"]),
            ("boss_http",[*phone,"test/boss_http_test.cpp"]),
            ("quick_http",[*phone,"test/quick_http_test.cpp"]),
            ("trial_v2_feedback",[*engine,"src/combat_feedback.cpp","src/trial_feedback.cpp","test/trial_v2_feedback_test.cpp"]),
            ("phone_session",[*phone,"test/phone_session_test.cpp"]),
            ("combat_http",[*phone,"test/combat_http_test.cpp"]),
            ("solo_board_api",[*phone,"test/solo_board_api_test.cpp"]),
            ("sd_service",["src/sd_service.cpp","test/sd_service_test.cpp"]),
            ("sd_http",[*phone,"test/sd_http_test.cpp"]),
            ("lobby_http",[*phone,"test/lobby_http_test.cpp"]),
            ("party_http",[*phone,"test/party_http_test.cpp"]),
        ]:
            if "src/trial_feedback.cpp" in sources:sources=[*sources,"src/brakk_feedback.cpp"]
            binary=str(Path(temporary)/name)
            web_support=["-Itest/support/web"] if name in {"warrior_http","burrower_http","sandbox_levels_http","sandbox_weapons_http","venomweaver_http","sandbox_http","narration_skip_http","state_stream_http","sorting_http","dawnweaver_http","dungeon_narration_http","dungeon_world_http","dungeon_acceptance","dungeon_http","phone_session","combat_http","solo_board_api","sd_service","sd_http","party_http","lobby_http","boss_http","quick_http","brakk_http","brakk_progression_http","brakk_test_lab_http","brakk_skill_bar_http","brakk_range_http","brakk_xp_http","talent_http","grind_http","enemy_instruction_http","equipment_http","weapons_http","potion_engine","bow_attack","audio_http"} else []
            if name=="training_readback_http":web_support=["-Itest/support/web"]
            if name=="dawn_progression_http":web_support=["-Itest/support/web"]
            if name=="multiphone_http":web_support=["-Itest/support/web"]
            run([compiler,"-std=c++11","-DPI=3.1415926535897932384626433832795","-Wall","-Wextra","-Werror",*web_support,"-Itest/support","-Iinclude",*sources,"-o",binary])
            extra=[str(equipment_snapshot)] if name=="equipment_http" else [str(range_snapshot)] if name=="brakk_range_http" else [str(bar_snapshot)] if name=="brakk_skill_bar_http" else [str(lab_snapshot)] if name=="brakk_test_lab_http" else [str(brakk_snapshot)] if name in {"brakk_http","brakk_progression_http"} else [str(Path(temporary)/"quick.json")] if name=="quick_http" else [str(boss_snapshot)] if name=="boss_http" else [str(Path(temporary)/"lobby.json")] if name=="lobby_http" else [str(api_snapshot)] if name=="phone_session" else [str(combat_snapshot)] if name=="combat_http" else [str(solo_snapshot)] if name=="solo_board_api" else []
            if name=="audio_http":extra=[str(audio_setup_snapshot)]
            if name=="state_stream_http":extra=[str(state_stream_snapshot)]
            if name=="narration_skip_http":extra=[str(narration_skip_snapshot)]
            if name=="sandbox_http":extra=[str(sandbox_snapshot)]
            if name=="training_readback_http":extra=[str(readback_snapshot)]
            if name=="sandbox_levels_http":extra=[str(sandbox_levels_snapshot)]
            if name=="sandbox_weapons_http":extra=[str(sandbox_weapons_snapshot)]
            if name=="venomweaver_http":extra=[str(venom_snapshot)]
            if name=="burrower_http":extra=[str(burrow_snapshot)]
            if name=="sorting_http":extra=[str(dungeon_snapshot)+"-sorting"]
            if name=="dawnweaver_http":extra=[str(dungeon_snapshot)+"-dawn"]
            if name=="dawn_progression_http":extra=[str(dawn_progression_snapshot)]
            if name=="multiphone_http":extra=[str(multiphone_snapshot)]
            if name=="dungeon_http":extra=[str(dungeon_snapshot)]
            if name=="dungeon_narration_http":extra=[str(dungeon_snapshot)+"-narration"]
            if name=="dungeon_world_http":extra=[str(dungeon_snapshot)+"-world"]
            if name=="dungeon_acceptance":extra=[str(dungeon_snapshot)+"-acceptance"]
            if name=="weapons_http":extra=[str(weapons_snapshot)]
            if name=="brakk_xp_http":extra=[str(xp_snapshot)]
            if name=="talent_http":extra=[str(talents_snapshot)]
            if name=="warrior_http":extra=[str(warrior_snapshot)]
            if name=="grind_http":extra=[str(grind_snapshot)]
            if name=="enemy_instruction_http":extra=[str(instruction_snapshot)]
            run([binary,*extra])
        actual=json.loads(api_snapshot.read_text())
        assert actual["application"]=="might-and-ruin-rpg" and len(actual["tiles"])==37
        assert actual["session"]["me"]==1 and actual["session"]["controllers"]==4
        hero=actual["session"]["heroes"][0]
        assert (hero["id"],hero["controller"],hero["patternId"],hero["tile"],hero["facing"],hero["presence"])==(1,1,1,1,0,"present")
        combat=json.loads(combat_snapshot.read_text())
        assert combat["session"]["heroCount"]==4 and len(combat["combat"]["units"])==6
        assert [(e["id"],e["label"],e["maxHp"],e["damage"]) for e in combat["combat"]["enemies"]]==[(5,"G1",60,15),(6,"G2",60,15)]
        assert combat["combat"]["attacks"]==[{"target":5,"damage":25},{"target":6,"damage":25}]
        hit=json.loads(Path(str(combat_snapshot)+".afterattack").read_text())["combat"]
        assert [e["hp"] for e in hit["enemies"]]==[60,35]
        assert hit["units"][0]["threats"]==[{"enemy":5,"value":0},{"enemy":6,"value":25}]
        generic=json.loads(Path(str(combat_snapshot)+".generic").read_text())["combat"]
        assert [e["label"] for e in generic["enemies"]]==["G1","S2","G3"]
        assert generic["enemies"][1]["name"]=='Stone "Sentry"\\watch\n'
        assert generic["enemies"][1]["hp"]==175 and len(generic["units"])==5
        run([node,"--check","phone-ui/board.js"])
        run([node,"--check","phone-ui/session.js"])
        run([node,"--check","phone-ui/client-identity.js"])
        run([node,"--check","phone-ui/maintenance.js"])
        run([node,"test/maintenance_ui_test.js"])
        run([node,"test/fullscreen_ui_test.js"])
        run([node,"--check","phone-ui/combat.js"])
        run([node,"--check","phone-ui/room.js"])
        run([node,"--check","phone-ui/ui.js"])
        for name in ("camera.js","pregame.js","trial-panel.js","world-layer.js","talents.js","equipment.js","quick-trial.js","app.js"):
            run([node,"--check","phone-ui/"+name])
        run([node,"test/session_ui_test.js","--api-state",str(api_snapshot),str(Path(temporary)/"lobby.json")])
        run([node,"test/combat_ui_test.js",str(combat_snapshot)])
        run([node,"test/disconnect_ui_test.js"])
        run([node,"test/trial_panel_test.js",str(boss_snapshot)])
        run([node,"test/brakk_test_lab_ui_test.js",str(lab_snapshot)])
        run([node,"test/brakk_skill_bar_test.js",str(bar_snapshot)])
        run([node,"test/brakk_range_ui_test.js",str(range_snapshot)])
        run([node,"test/brakk_xp_ui_test.js",str(xp_snapshot)])
        run([node,"test/talent_tree_ui_test.js",str(talents_snapshot)])
        run([node,"test/warrior_ui_test.js",str(warrior_snapshot)])
        run([node,"test/grind_ui_test.js",str(grind_snapshot)])
        run([node,"test/enemy_inventory_ui_test.js",str(grind_snapshot)])
        run([node,"test/equipment_ui_test.js",str(equipment_snapshot)])
        run([node,"test/loot_ui_test.js",str(equipment_snapshot)])
        run([node,"test/weapons_ui_test.js",str(weapons_snapshot)])
        run([node,"test/dungeon_ui_test.js",str(dungeon_snapshot)])
        run([node,"test/sorting_ui_test.js",str(dungeon_snapshot)+"-sorting"])
        run([node,"test/dawnweaver_ui_test.js",str(dungeon_snapshot)+"-dawn"])
        run([node,"test/dawn_progression_ui_test.js",str(dawn_progression_snapshot)])
        run([node,"test/multiphone_ui_test.js",str(multiphone_snapshot)])
        run([node,"test/dawn_timing_ui_test.js",str(dungeon_snapshot)+"-dawn"])
        run([node,"test/fullscreen_skill_input_ui_test.js",str(dungeon_snapshot)+"-dawn",str(boss_snapshot),str(warrior_snapshot)+".full"])
        run([node,"test/dungeon_narration_ui_test.js",str(dungeon_snapshot)+"-narration"])
        run([node,"test/short_move_ui_test.js",str(grind_snapshot)])
        run([node,"test/brakk_level_switch_test.js",str(brakk_snapshot)])
        run([node,"test/brakk_progression_ui_test.js",str(brakk_snapshot)])
        run([node,"test/brakk_panel_test.js",str(brakk_snapshot)])
        run([node,"test/brakk_layout_test.js",str(brakk_snapshot),str(boss_snapshot)])
        run([node,"test/audio_ui_test.js",str(brakk_snapshot)])
        run([node,"test/volume_setup_ui_test.js",str(audio_setup_snapshot)])
        run([node,"test/state_stream_ui_test.js",str(state_stream_snapshot)])
        run([node,"test/narration_skip_ui_test.js",str(narration_skip_snapshot)])
        run([node,"test/sandbox_ui_test.js",str(sandbox_snapshot)])
        run([node,"test/damage_readback_ui_test.js",str(readback_snapshot),str(dungeon_snapshot)+"-dawn"])
        run([node,"test/sandbox_levels_ui_test.js",str(sandbox_levels_snapshot)])
        run([node,"test/sandbox_weapons_ui_test.js",str(sandbox_weapons_snapshot)])
        run([node,"test/venomweaver_ui_test.js",str(venom_snapshot)])
        run([node,"test/burrower_ui_test.js",str(burrow_snapshot)])
        run([node,"test/quick_trial_ui_test.js",str(Path(temporary)/"quick.json")])
        run([node,"test/room_ui_test.js",str(combat_snapshot),str(solo_snapshot)])
        solo=json.loads(solo_snapshot.read_text())
        assert solo["session"]["heroCount"]==solo["combat"]["partySize"]==1
        assert len(solo["room"]["floor"])==41 and len(solo["combat"]["enemies"])==2
    print("Hostchecks geslaagd. Dit is geen ESP32-build of fysieke bordtest.")

if __name__=="__main__": main()
