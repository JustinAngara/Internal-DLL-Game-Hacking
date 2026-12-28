import { Link } from 'react-router-dom';
import styled from 'styled-components';

const FooterEl = styled.footer`
  flex-shrink: 0;
  background: var(--ink-sunken);
  border-top: 1px solid var(--line);
  margin-top: var(--sp-9);
`;

const Inner = styled.div`
  width: 100%;
  max-width: var(--container);
  margin-inline: auto;
  padding-inline: var(--gutter);
  padding-block: var(--sp-7);
  display: grid;
  grid-template-columns: 1.6fr 1fr 1fr;
  gap: var(--sp-6);
  align-items: start;

  @media (max-width: 48rem) {
    grid-template-columns: 1fr;
    gap: var(--sp-5);
  }
`;

const Mark = styled.p`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.32em;
  color: var(--bronze);
  margin-bottom: var(--sp-3);
`;

const Note = styled.p`
  max-width: 34ch;
  color: var(--paper-dim);
  font-size: var(--text-sm);
`;

const Links = styled.nav`
  display: flex;
  flex-direction: column;
  gap: var(--sp-3);
`;

const FooterLink = styled(Link)`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  color: var(--paper-dim);
  width: fit-content;
  transition: color var(--dur) var(--ease);

  &:hover {
    color: var(--bronze-bright);
  }
`;

const Meta = styled.div`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  color: var(--paper-faint);
  text-align: right;
  line-height: 1.8;

  @media (max-width: 48rem) {
    text-align: left;
  }
`;

const Footer = () => {
  const year = new Date().getFullYear();

  return (
    <FooterEl>
      <Inner>
        <div>
          <Mark aria-hidden="true">ΘΕΟΜΑΧΙΑ</Mark>
          <Note>
            An internal reference to the services — the delivery line, the
            anti-cheat, the tooling, and the kernel driver.
          </Note>
        </div>

        <Links aria-label="Footer">
          <FooterLink to="/services">Services</FooterLink>
          <FooterLink to="/architecture">Architecture</FooterLink>
          <FooterLink to="/about">About</FooterLink>
        </Links>

        <Meta>
          <p>Internal research reference · {year}</p>
        </Meta>
      </Inner>
    </FooterEl>
  );
};

export default Footer;
