EMPTY = -1


def simulate(pages, frame_count, on_step):
    frames = [EMPTY] * frame_count
    hits = faults = 0
    for step, page in enumerate(pages):
        is_hit = page in frames
        if is_hit:
            hits += 1
        else:
            faults += 1
            try:
                target = frames.index(EMPTY)
            except ValueError:
                next_uses = []
                for resident in frames:
                    try:
                        next_uses.append(pages.index(resident, step + 1))
                    except ValueError:
                        next_uses.append(len(pages))
                target = max(range(frame_count), key=next_uses.__getitem__)
            frames[target] = page
        on_step(step, page, frames, is_hit)
    return {"frames": frames, "hits": hits, "faults": faults}
