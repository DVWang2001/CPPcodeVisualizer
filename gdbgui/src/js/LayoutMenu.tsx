import React from "react";
import { store } from "statorgfc";
import { currentLayoutTokens, requestRemember } from "./lessonLayout";

/** 頂欄的「布局 ▾」：字幕黑框開關、記住布局。樣式沿用「檔案 ▾」的選單。 */
export default class LayoutMenu extends React.Component<{ disabled?: boolean }, any> {
  wrapRef = React.createRef<HTMLSpanElement>();

  constructor(props: any) {
    super(props);
    this.state = { open: false };
    (store as any).connectComponentState(this, ["caption_hidden", "edit_mode"]);
  }

  componentDidMount() {
    document.addEventListener("mousedown", this.closeOutside);
    document.addEventListener("keydown", this.closeOnEscape);
    this.syncCaption();
  }

  componentDidUpdate() {
    this.syncCaption();
  }

  componentWillUnmount() {
    document.removeEventListener("mousedown", this.closeOutside);
    document.removeEventListener("keydown", this.closeOnEscape);
    document.body.classList.remove("caption-hidden");
  }

  closeOutside = (e: MouseEvent) => {
    if (this.state.open && !this.wrapRef.current?.contains(e.target as Node)) this.setState({ open: false });
  };

  closeOnEscape = (e: KeyboardEvent) => {
    if (this.state.open && e.key === "Escape") this.setState({ open: false });
  };

  /** 編輯模式的底部是標準輸入／輸出，不能收，所以只在執行時收起（樣式在 ide-theme.css）。 */
  syncCaption() {
    const hide = !!this.state.caption_hidden && !this.state.edit_mode;
    if (document.body.classList.contains("caption-hidden") === hide) return;
    document.body.classList.toggle("caption-hidden", hide);
    window.dispatchEvent(new Event("resize")); // 編輯器與呼叫歷史圖重新量高度
  }

  remember = () => {
    this.setState({ open: false });
    requestRemember("目前的布局", currentLayoutTokens());
  };

  render() {
    const { open, caption_hidden } = this.state;
    return (
      <span className="file-menu-wrap" ref={this.wrapRef}>
        <button
          type="button"
          data-testid="layout-menu"
          aria-haspopup="true"
          aria-expanded={open}
          disabled={this.props.disabled}
          className="btn btn-default btn-sm toolbar-btn"
          title="字幕黑框、記住布局"
          onClick={() => this.setState({ open: !open })}
        >
          布局 ▾
        </button>
        <div className={"file-menu-pop" + (open ? " open" : "")}>
          <span className="toolbar-group">
            <label className="toolbar-toggle" title="取消勾選後，執行時底部的字幕黑框會收起來，語音照常播放">
              <input
                type="checkbox"
                data-testid="caption-toggle"
                checked={!caption_hidden}
                onChange={e => store.set("caption_hidden", !e.target.checked)}
              />
              顯示字幕黑框
            </label>
            <button
              type="button"
              data-testid="remember-layout"
              className="btn btn-default btn-sm toolbar-btn"
              title="把目前的欄寬、上下比例、右側面板高度與字幕黑框寫進 //@ @layout 註解（再按「存到我的帳號」才會存檔）"
              onClick={this.remember}
            >
              <span className="glyphicon glyphicon-pushpin" />記住布局
            </button>
          </span>
        </div>
      </span>
    );
  }
}
