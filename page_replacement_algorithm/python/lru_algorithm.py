EMPTY = -1


def simulate(pages, frame_count, on_step):
    frames = [EMPTY] * frame_count
    last_used = [-1] * frame_count
    hits = faults = 0
    for step, page in enumerate(pages):
        hit_index = frames.index(page) if page in frames else -1
        is_hit = hit_index != -1
        if is_hit:
            hits += 1
            last_used[hit_index] = step
        else:
            faults += 1
            try:
                target = frames.index(EMPTY)
            except ValueError:
                target = min(range(frame_count), key=last_used.__getitem__)
            frames[target] = page
            last_used[target] = step
        on_step(step, page, frames, is_hit)
    return {"frames": frames, "hits": hits, "faults": faults}
