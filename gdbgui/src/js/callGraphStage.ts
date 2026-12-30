// How tall the call graph's stage may be: whatever the sidebar has left over.
export const STAGE_MIN_H = 170;
export const STAGE_MAX_H = 560;

const clamp = (h: number) => Math.round(Math.max(STAGE_MIN_H, Math.min(STAGE_MAX_H, h)));

/** 舞台高度 = 可用高度 − 舞台以外的內容高度，夾在 MIN~MAX；量不到側欄時回傳 null。
 *  內容高度要逐塊量：內容比側欄短時 scrollHeight 等於 clientHeight，拿它來減會得到
 *  「剩餘空間 = 舞台目前的高度」，舞台縮小一次之後就再也長不回來。
 *  每一項都先扣掉舞台自己的高度，所以結果跟目前舞台高度無關，不會自己跟自己震盪。 */
export function stageHeight(stage: HTMLElement): number | null {
    const scroller = stage.closest(".right-sidebar-content") as HTMLElement | null;
    if (!scroller) return null;

    // 老師勾選過面板：RightSidebar 已經把這個面板的高度算好寫在內容區上，填滿它。
    const body = stage.closest("#callgraph") as HTMLElement | null;
    if (body && body.style.height) {
        const content = body.firstElementChild as HTMLElement | null;
        return clamp(body.clientHeight - ((content ? content.offsetHeight : 0) - stage.offsetHeight));
    }

    // 沒有勾選設定：面板是自然高度，即時課堂那格會被拉長，所以量它裡面的內容。
    const panels = scroller.querySelector(".sidebar-collapsers") as HTMLElement | null;
    if (!panels) return null;
    const slot = scroller.querySelector(".live-quiz-slot-flex") as HTMLElement | null;
    const slotContent = slot
        ? Array.from(slot.children).reduce((sum, c) => sum + (c as HTMLElement).offsetHeight, 0)
        : 0;
    const slotH = slot ? Math.max(parseFloat(getComputedStyle(slot).minHeight) || 0, slotContent) : 0;
    return clamp(scroller.clientHeight - slotH - (panels.offsetHeight - stage.offsetHeight));
}
