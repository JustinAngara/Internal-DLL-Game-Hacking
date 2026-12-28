import { useState } from 'react';
import { NavLink, Link } from 'react-router-dom';
import styled from 'styled-components';

const nav = [
  { to: '/services', label: 'Services' },
  { to: '/architecture', label: 'Architecture' },
  { to: '/about', label: 'About' },
];

const HeaderEl = styled.header`
  position: sticky;
  top: 0;
  z-index: 50;
  background: color-mix(in srgb, var(--ink) 82%, transparent);
  backdrop-filter: blur(10px);
  border-bottom: 1px solid var(--line);
`;

const Inner = styled.div`
  width: 100%;
  max-width: var(--container);
  margin-inline: auto;
  padding-inline: var(--gutter);
  height: var(--header-h);
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: var(--sp-5);
`;

const Brand = styled(Link)`
  display: inline-flex;
  align-items: baseline;
  gap: var(--sp-3);
  white-space: nowrap;
`;

const BrandMark = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.32em;
  color: var(--bronze);
`;

const BrandName = styled.span`
  font-family: var(--font-display);
  font-size: var(--text-md);
  font-weight: 500;
  letter-spacing: 0.01em;
`;

const Toggle = styled.button`
  display: none;
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  letter-spacing: 0.04em;
  color: var(--paper);
  border: 1px solid var(--line-strong);
  border-radius: var(--radius);
  padding: var(--sp-2) var(--sp-4);
  transition: border-color var(--dur) var(--ease);

  &:hover {
    border-color: var(--bronze);
  }

  @media (max-width: 42rem) {
    display: inline-block;
  }
`;

const NavItem = styled(NavLink)`
  position: relative;
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  letter-spacing: 0.02em;
  color: var(--paper-dim);
  padding-block: var(--sp-2);
  transition: color var(--dur) var(--ease);

  &::after {
    content: '';
    position: absolute;
    left: 0;
    bottom: 0;
    width: 100%;
    height: 1px;
    background: var(--bronze);
    transform: scaleX(0);
    transform-origin: left;
    transition: transform var(--dur) var(--ease);
  }

  &:hover {
    color: var(--paper);
  }

  &:hover::after {
    transform: scaleX(1);
  }

  &.active {
    color: var(--paper);
  }

  &.active::after {
    transform: scaleX(1);
  }
`;

const Nav = styled.nav`
  display: flex;
  align-items: center;
  gap: var(--sp-6);

  @media (max-width: 42rem) {
    position: absolute;
    top: var(--header-h);
    left: 0;
    right: 0;
    flex-direction: column;
    align-items: flex-start;
    gap: 0;
    background: var(--ink-raised);
    border-bottom: 1px solid var(--line);
    padding: var(--sp-2) var(--gutter) var(--sp-4);
    max-height: ${(p) => (p.$open ? '60vh' : '0')};
    overflow: hidden;
    visibility: ${(p) => (p.$open ? 'visible' : 'hidden')};
    transition: max-height var(--dur-slow) var(--ease),
      visibility var(--dur-slow) var(--ease);

    ${NavItem} {
      width: 100%;
      padding-block: var(--sp-4);
      border-bottom: 1px solid var(--line-faint);
      font-size: var(--text-base);
    }

    ${NavItem}::after {
      display: none;
    }
  }
`;

const Header = () => {
  const [open, setOpen] = useState(false);

  return (
    <HeaderEl>
      <Inner>
        <Brand to="/" onClick={() => setOpen(false)}>
          <BrandMark aria-hidden="true">ΘΕΟΜΑΧΙΑ</BrandMark>
          <BrandName>Theomachy</BrandName>
        </Brand>

        <Toggle
          type="button"
          aria-expanded={open}
          aria-controls="primary-nav"
          onClick={() => setOpen((v) => !v)}
        >
          {open ? 'Close' : 'Menu'}
        </Toggle>

        <Nav id="primary-nav" $open={open} aria-label="Primary">
          {nav.map((item) => (
            <NavItem key={item.to} to={item.to} onClick={() => setOpen(false)}>
              {item.label}
            </NavItem>
          ))}
        </Nav>
      </Inner>
    </HeaderEl>
  );
};

export default Header;
